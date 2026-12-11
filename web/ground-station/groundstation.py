"""RobotDog ground station.

Runs on a laptop that has joined the RobotDog Wi-Fi hotspot. It:
  * records the dog's telemetry 4 times a second (tilt, heading, acceleration, temperature,
    leg angles, mood, pose, motors, sensor health, events) into memory and a CSV file;
  * serves a big-screen dashboard at http://localhost:8080 with live charts, an event log,
    and the dog's own control page (same buttons as the phone);
  * passes control commands from that page through to the dog.

Only Python's standard library is used, so nothing needs installing. The hotspot has no
internet, so the dashboard does not load anything from the web either.

Run (from the repository folder):
    python web\\ground-station\\groundstation.py
Options:
    --dog 192.168.4.1     the dog's address (default)
    --port 8080           the dashboard port on this laptop
    --share               also let other computers on this laptop's other networks open the
                          dashboard (view only: they cannot move the dog)
    --share-control       like --share, but other computers can control the dog too

Safety: the dog's own limits still apply (5-minute arming, STOP, tip-over stop). Telemetry
polling uses /state?watch=1, which does NOT count as a check-in, so the dog's 4-second
"page went away" motor stop still works if the control page is closed.
Recordings go to build/telemetry/ (ignored by git).
"""
import argparse
import collections
import csv
import datetime
import json
import os
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
POLL_S = 0.25            # telemetry rate: 4 times a second
HISTORY_S = 15 * 60      # keep the last 15 minutes in memory for the charts
# Paths that are forwarded to the dog unchanged (they belong to the dog's own phone page).
DOG_PATHS = ("/state", "/cmd", "/face", "/cal", "/calset", "/calswing")
CONTROL_PATHS = ("/cmd", "/calset", "/calswing", "/cal")   # these can change or move the dog
CSV_FIELDS = ["time", "connected", "latency_ms", "mood", "pose", "trick", "armed", "left", "moving",
              "fl", "fr", "bl", "br", "tail", "tx", "ty", "hd", "ax", "ay", "az", "temp",
              "imu", "oled", "pca", "react", "tipped", "event"]


class Telemetry:
    """Polls the dog in a background thread and keeps history, events and a CSV recording."""

    def __init__(self, dog):
        self.dog = dog
        self.lock = threading.Lock()
        self.history = collections.deque(maxlen=int(HISTORY_S / POLL_S))
        self.events = collections.deque(maxlen=500)
        self.latest = {"connected": False}
        self.last_seen = None
        self.started = time.time()
        os.makedirs(os.path.join(REPO, "build", "telemetry"), exist_ok=True)
        name = datetime.datetime.now().strftime("%Y%m%d-%H%M%S") + ".csv"
        self.csv_path = os.path.join(REPO, "build", "telemetry", name)
        self.csv_file = open(self.csv_path, "w", newline="", encoding="utf-8")
        self.csv = csv.DictWriter(self.csv_file, fieldnames=CSV_FIELDS, extrasaction="ignore")
        self.csv.writeheader()

    def note(self, text):
        """Add one line to the event log (shown on the dashboard)."""
        with self.lock:
            self.events.append({"t": time.time(), "text": text})

    def run(self):
        prev = {}
        while True:
            t0 = time.time()
            try:
                with urllib.request.urlopen(f"http://{self.dog}/state?watch=1", timeout=1.5) as r:
                    s = json.loads(r.read().decode("utf-8"))
                s["connected"] = True
                s["latency_ms"] = round((time.time() - t0) * 1000)
                if not prev.get("connected"):
                    self.note("Connected to the dog.")
                # Log what changed, so the club can follow what happened and when.
                for key, label in (("mood", "Mood"), ("pose", "Pose"), ("trick", "Trick"), ("armed", "Motors on"),
                                   ("tipped", "Tipped over"), ("imu", "Motion sensor OK"), ("oled", "Face screen OK"),
                                   ("pca", "Servo driver OK"), ("event", "Dog says")):
                    if key in prev and s.get(key) != prev.get(key) and s.get(key) not in ("", None):
                        self.note(f"{label}: {s.get(key)}")
                self.last_seen = time.time()
            except (urllib.error.URLError, OSError, ValueError):
                s = {"connected": False}
                if prev.get("connected"):
                    self.note("Lost the dog. Is this laptop still on the RobotDog Wi-Fi?")
            s["time"] = time.time()
            with self.lock:
                self.latest = s
                self.history.append(s)
            row = dict(s)
            if "deg" in s:
                row.update(zip(("fl", "fr", "bl", "br", "tail"), s["deg"]))
            row["time"] = datetime.datetime.fromtimestamp(s["time"]).isoformat(timespec="milliseconds")
            self.csv.writerow(row)
            self.csv_file.flush()
            prev = s
            time.sleep(max(0.0, POLL_S - (time.time() - t0)))


def make_handler(tele, args):
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def local(self):
            return self.client_address[0] in ("127.0.0.1", "::1")

        def send(self, code, body, ctype):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def send_json(self, obj, code=200):
            self.send(code, json.dumps(obj).encode("utf-8"), "application/json")

        def forward(self):
            """Pass a request through to the dog and its answer back."""
            path = urllib.parse.urlparse(self.path).path
            if path in CONTROL_PATHS and not self.local() and not args.share_control:
                q = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query)
                if path != "/cal" or "save" in q or "reload" in q:
                    self.send_json({"event": "View only: control the dog from the ground-station laptop."}, 403)
                    return
            try:
                with urllib.request.urlopen(f"http://{args.dog}{self.path}", timeout=2) as r:
                    body, ctype = r.read(), r.headers.get("Content-Type", "application/octet-stream")
                if path == "/cmd":
                    c = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query).get("c", [""])[0]
                    tele.note(f"Command sent: {c}" + ("" if self.local() else f" (from {self.client_address[0]})"))
                self.send(200, body, ctype)
            except (urllib.error.URLError, OSError) as e:
                self.send_json({"event": f"Dog not reachable: {e}"}, 502)

        def do_GET(self):
            u = urllib.parse.urlparse(self.path)
            q = urllib.parse.parse_qs(u.query)
            if u.path == "/":
                with open(os.path.join(HERE, "dashboard.html"), "rb") as f:
                    self.send(200, f.read(), "text/html; charset=utf-8")
            elif u.path == "/phone":           # the dog's own control page, served through here
                try:
                    with urllib.request.urlopen(f"http://{args.dog}/", timeout=3) as r:
                        self.send(200, r.read(), "text/html; charset=utf-8")
                except (urllib.error.URLError, OSError):
                    self.send(502, b"<body style='font-family:sans-serif;background:#111;color:#eee'>"
                                   b"<p>The dog's control page is not reachable yet. Join the RobotDog Wi-Fi, "
                                   b"then reload.</p></body>", "text/html")
            elif u.path == "/api/live":
                since = float(q.get("since", ["0"])[0])
                with tele.lock:
                    hist = [h for h in tele.history if h["time"] > since]
                    events = [e for e in tele.events if e["t"] > since]
                    latest = dict(tele.latest)
                self.send_json({"latest": latest, "history": hist, "events": events,
                                "csv": os.path.relpath(tele.csv_path, REPO), "dog": args.dog,
                                "control": self.local() or args.share_control, "now": time.time()})
            elif u.path == "/api/csv":
                with open(tele.csv_path, "rb") as f:
                    self.send(200, f.read(), "text/csv")
            elif u.path in DOG_PATHS:
                self.forward()
            else:
                self.send(404, b"not found", "text/plain")

    return Handler


def main():
    ap = argparse.ArgumentParser(description="RobotDog ground station")
    ap.add_argument("--dog", default="192.168.4.1")
    ap.add_argument("--port", type=int, default=8080)
    ap.add_argument("--share", action="store_true")
    ap.add_argument("--share-control", action="store_true")
    args = ap.parse_args()
    tele = Telemetry(args.dog)
    threading.Thread(target=tele.run, daemon=True).start()
    host = "0.0.0.0" if (args.share or args.share_control) else "127.0.0.1"
    server = ThreadingHTTPServer((host, args.port), make_handler(tele, args))
    print(f"RobotDog ground station: open http://localhost:{args.port}")
    print(f"Talking to the dog at {args.dog}. Recording to {os.path.relpath(tele.csv_path, REPO)}")
    if host == "0.0.0.0":
        print("Other computers can open http://<this laptop's address>:%d (%s)." %
              (args.port, "they can control the dog" if args.share_control else "view only"))
    print("Press Ctrl+C to stop.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("Stopped.")


if __name__ == "__main__":
    main()
