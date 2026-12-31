"""RobotDog ground station.

Runs on a laptop that has joined the (open) RobotDog Wi-Fi hotspot. It:
  * records everything the dog reports, 4 times a second, into a session folder;
  * serves a big-screen dashboard at http://localhost:8080 in three modes
    (Kid, High school, College) next to the dog's own control page;
  * passes control commands from the dashboard through to the dog;
  * writes a session report (report.md) with analysis that people, and Claude, can read.

Only Python's standard library is used, so nothing needs installing. The hotspot has no
internet, so the dashboard does not load anything from the web either.

Run (from the repository folder):
    python web\\ground-station\\groundstation.py
or the one-click script web\\ground-station\\start-groundstation.ps1.
Options:
    --dog 192.168.4.1     the dog's address (default)
    --port 8080           the dashboard port on this laptop
    --share               other computers on this laptop's other networks may VIEW the dashboard
    --share-control       ... and may also control the dog

Each run makes a folder build/telemetry/<date-time>/ (git ignores build/) containing:
    session.json      when, which dog, which firmware, which options
    telemetry.csv     every status reading (4 per second)
    events.jsonl      one JSON object per line: commands sent, things that changed, link drops
    calibration.jsonl the dog's calibration, recorded at the start and whenever it changes
    report.md         analysis, written on Ctrl+C or when "Make report" is pressed
To have Claude study a session, ask: "analyze the latest ground-station session".

Safety: the dog's own limits still apply (Motors on, 5-minute limit, STOP, tip-over stop).
Recording uses /state?watch=1 and /cal?watch=1, which do NOT count as a control-page check-in,
so the dog's 4-second "page went away" motor stop still works if the control page is closed.
"""
import argparse
import collections
import csv
import datetime
import json
import os
import statistics
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
POLL_S = 0.25            # recording rate: 4 times a second
CAL_EVERY_S = 10         # how often the calibration is checked for changes
HISTORY_S = 15 * 60      # last 15 minutes kept in memory for the charts
# Paths forwarded to the dog unchanged (they belong to the dog's own phone page).
DOG_PATHS = ("/state", "/cmd", "/face", "/cal", "/calset", "/calswing")
CONTROL_PATHS = ("/cmd", "/calset", "/calswing", "/cal")   # these can change or move the dog
CSV_FIELDS = ["time", "connected", "latency_ms", "mood", "pose", "trick", "armed", "left", "moving",
              "fl", "fr", "bl", "br", "tail", "tx", "ty", "hd", "ax", "ay", "az", "temp",
              "imu", "oled", "pca", "react", "tipped", "bat", "bst", "up", "fw", "event"]
MOTION_COMMANDS = {"stand", "sit", "bow", "lie", "lean", "wag", "shake", "scratch", "pee", "walk",
                   "awake", "happy", "sleepy", "curious", "surprised", "cool", "cheeky"}


def now_iso(t=None):
    return datetime.datetime.fromtimestamp(t or time.time()).isoformat(timespec="milliseconds")


class Session:
    """One recording: polls the dog, keeps history in memory and writes the session folder."""

    def __init__(self, args):
        self.args = args
        self.dog = args.dog
        self.lock = threading.Lock()
        self.history = collections.deque(maxlen=int(HISTORY_S / POLL_S))
        self.events = collections.deque(maxlen=1000)
        self.latest = {"connected": False}
        self.started = time.time()
        self.cal = None
        self.fw = None
        stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
        self.dir = os.path.join(REPO, "build", "telemetry", stamp)
        os.makedirs(self.dir, exist_ok=True)
        self.csv_file = open(self.path("telemetry.csv"), "w", newline="", encoding="utf-8")
        self.csv = csv.DictWriter(self.csv_file, fieldnames=CSV_FIELDS, extrasaction="ignore")
        self.csv.writeheader()
        self.events_file = open(self.path("events.jsonl"), "a", encoding="utf-8")
        self.cal_file = open(self.path("calibration.jsonl"), "a", encoding="utf-8")
        self.write_session_json()

    def path(self, name):
        return os.path.join(self.dir, name)

    def rel(self, name=""):
        return os.path.relpath(self.path(name) if name else self.dir, REPO)

    def write_session_json(self):
        info = {"started": now_iso(self.started), "dog": self.dog, "firmware": self.fw,
                "poll_s": POLL_S, "share": self.args.share, "share_control": self.args.share_control,
                "notes": "Leg angles are what the board SENT; servos give no position feedback. "
                         "Heading is gyro-only and drifts. tx/ty are tilt from gravity (degrees)."}
        with open(self.path("session.json"), "w", encoding="utf-8") as f:
            json.dump(info, f, indent=2)

    def note(self, kind, text, **extra):
        """Record one event (shown on the dashboard and saved in events.jsonl)."""
        e = {"t": time.time(), "time": now_iso(), "kind": kind, "text": text}
        e.update(extra)
        with self.lock:
            self.events.append(e)
            self.events_file.write(json.dumps(e) + "\n")
            self.events_file.flush()

    def fetch(self, path, timeout=1.5):
        with urllib.request.urlopen(f"http://{self.dog}{path}", timeout=timeout) as r:
            return json.loads(r.read().decode("utf-8"))

    def check_cal(self):
        """Save the calibration whenever it differs from the last one seen."""
        try:
            c = self.fetch("/cal?watch=1")
        except (urllib.error.URLError, OSError, ValueError):
            return
        legs = c.get("legs")
        if legs and legs != self.cal:
            first = self.cal is None
            self.cal = legs
            with self.lock:
                self.cal_file.write(json.dumps({"time": now_iso(), "legs": legs}) + "\n")
                self.cal_file.flush()
            self.note("calibration", "Calibration recorded." if first else "Calibration changed.", legs=legs)

    def run(self):
        prev = {}
        last_cal = 0
        while True:
            t0 = time.time()
            try:
                s = self.fetch("/state?watch=1")
                s["connected"] = True
                s["latency_ms"] = round((time.time() - t0) * 1000)
                if not prev.get("connected"):
                    self.note("link", "Connected to the dog.")
                if s.get("fw") and s.get("fw") != self.fw:
                    self.fw = s["fw"]
                    self.write_session_json()
                    self.note("firmware", f"Dog firmware: {self.fw}")
                if prev.get("up") is not None and s.get("up", 0) < prev["up"]:
                    self.note("reboot", "The dog restarted (its uptime went back to zero).")
                # Record what changed, so people and Claude can follow what happened and when.
                for key, label in (("mood", "Mood"), ("pose", "Pose"), ("trick", "Trick"), ("armed", "Motors on"),
                                   ("moving", "Moving"), ("tipped", "Tipped over"), ("imu", "Motion sensor OK"),
                                   ("oled", "Face screen OK"), ("pca", "Servo driver OK"), ("react", "Reactions on"), ("bst", "Battery"),
                                   ("event", "Dog says")):
                    if key in prev and s.get(key) != prev.get(key) and s.get(key) not in ("", None):
                        self.note("change", f"{label}: {s.get(key)}", key=key, value=s.get(key))
            except (urllib.error.URLError, OSError, ValueError):
                s = {"connected": False}
                if prev.get("connected"):
                    self.note("link", "Lost the dog. Is this laptop still on the RobotDog Wi-Fi?")
            s["time"] = time.time()
            with self.lock:
                self.latest = s
                self.history.append(s)
                row = dict(s)
                if "deg" in s:
                    row.update(zip(("fl", "fr", "bl", "br", "tail"), s["deg"]))
                row["time"] = now_iso(s["time"])
                self.csv.writerow(row)
                self.csv_file.flush()
            if s["connected"] and time.time() - last_cal > CAL_EVERY_S:
                last_cal = time.time()
                self.check_cal()
            prev = s
            time.sleep(max(0.0, POLL_S - (time.time() - t0)))

    # ------------------------------------------------------------------ analysis
    def analyze(self):
        """Numbers for the College view and the report, from the whole session so far."""
        rows = read_csv(self.path("telemetry.csv"))
        events = read_jsonl(self.path("events.jsonl"))
        return analyze(rows, events)

    def make_report(self):
        a = self.analyze()
        text = report_markdown(a, self)
        with open(self.path("report.md"), "w", encoding="utf-8") as f:
            f.write(text)
        return text


def read_csv(path):
    with open(path, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def read_jsonl(path):
    out = []
    with open(path, encoding="utf-8") as f:
        for line in f:
            try:
                out.append(json.loads(line))
            except ValueError:
                pass
    return out


def num(v):
    try:
        return float(v)
    except (TypeError, ValueError):
        return None


def spread(values):
    """min / mean / max / standard deviation of a list of numbers (None if empty)."""
    v = [x for x in values if x is not None]
    if not v:
        return None
    return {"n": len(v), "min": round(min(v), 2), "mean": round(statistics.fmean(v), 2), "max": round(max(v), 2),
            "sd": round(statistics.pstdev(v), 2)}


def ts(row):
    return datetime.datetime.fromisoformat(row["time"]).timestamp()


def analyze(rows, events):
    """Turn a session's readings and events into findings. Every number here is measured or sent;
    nothing is guessed. Tilt is the only direct evidence of what the body physically did."""
    a = {}
    if not rows:
        return {"empty": True}
    t0, t1 = ts(rows[0]), ts(rows[-1])
    on = [r for r in rows if r["connected"] == "True"]
    a["duration_s"] = round(t1 - t0, 1)
    a["samples"] = len(rows)
    a["connected_pct"] = round(100 * len(on) / len(rows), 1)
    a["link_drops"] = sum(1 for e in events if e.get("kind") == "link" and e["text"].startswith("Lost"))
    a["reboots"] = sum(1 for e in events if e.get("kind") == "reboot")
    lat = [num(r["latency_ms"]) for r in on]
    a["latency_ms"] = spread(lat)
    if lat:
        s = sorted(x for x in lat if x is not None)
        a["latency_ms"]["p95"] = s[int(0.95 * (len(s) - 1))]
    a["firmware"] = sorted({r["fw"] for r in on if r.get("fw")})
    # Sensor health: share of readings where each part was not OK.
    a["faults_pct"] = {k: round(100 * sum(1 for r in on if r[k] != "True") / max(1, len(on)), 1)
                       for k in ("imu", "oled", "pca")}
    a["tipped_samples"] = sum(1 for r in on if r["tipped"] == "True")
    a["temp_c"] = spread(num(r["temp"]) for r in on)
    a["armed_s"] = round(sum(POLL_S for r in on if r["armed"] == "True"), 1)
    a["moving_s"] = round(sum(POLL_S for r in on if r["moving"] == "True"), 1)
    # Body tilt per pose while the dog is still (not moving): does a pose really change the body?
    per_pose = collections.defaultdict(list)
    for r in on:
        if r["moving"] != "True" and r["armed"] == "True":
            per_pose[r["pose"]].append(r)
    a["tilt_by_pose"] = {p: {"seconds": round(len(v) * POLL_S, 1), "nose_up_down": spread(num(x["tx"]) for x in v),
                             "lean": spread(num(x["ty"]) for x in v),
                             "legs_sent": [round(statistics.fmean(num(x[k]) or 0 for x in v)) for k in ("fl", "fr", "bl", "br")]}
                         for p, v in per_pose.items()}
    base = a["tilt_by_pose"].get("stand")
    if base and base["nose_up_down"]:
        for p, d in a["tilt_by_pose"].items():
            if d["nose_up_down"]:
                d["nose_change_vs_stand"] = round(d["nose_up_down"]["mean"] - base["nose_up_down"]["mean"], 1)
                d["lean_change_vs_stand"] = round(d["lean"]["mean"] - base["lean"]["mean"], 1)
    # Heading drift while completely still (motors off, not moving): gyro quality.
    still = [r for r in on if r["armed"] != "True" and r["moving"] != "True"]
    if len(still) > 40:
        dt = ts(still[-1]) - ts(still[0])
        dh = (num(still[-1]["hd"]) or 0) - (num(still[0]["hd"]) or 0)
        a["heading_drift_deg_per_min"] = round(60 * dh / dt, 2) if dt > 0 else None
    # Command timing: from a command sent through the ground station to the dog moving and stopping.
    cmds = [e for e in events if e.get("kind") == "command"]
    a["commands"] = dict(collections.Counter(e.get("command", "?") for e in cmds))
    timing = []
    for e in cmds:
        c = e.get("command", "")
        if c.split(" ")[0] not in MOTION_COMMANDS:
            continue
        after = [r for r in on if ts(r) >= e["t"] and ts(r) <= e["t"] + 20]
        start = next((r for r in after if r["moving"] == "True"), None)
        stop = None
        if start:
            stop = next((r for r in after if ts(r) > ts(start) and r["moving"] != "True"), None)
        timing.append({"command": c, "time": e["time"],
                       "start_s": round(ts(start) - e["t"], 2) if start else None,
                       "moving_s": round(ts(stop) - ts(start), 2) if start and stop else None,
                       "result": "moved" if start else (e.get("reply") or "did not move")})
    a["command_timing"] = timing
    a["no_motion_commands"] = [t for t in timing if t["start_s"] is None]
    a["events_by_kind"] = dict(collections.Counter(e.get("kind") for e in events))
    a["dog_messages"] = [e["text"] for e in events if e.get("key") == "event"][-30:]
    return a


def fmt(d):
    """Readable form of a spread() result."""
    if not d:
        return "no data"
    extra = f", 95% under {d['p95']}" if "p95" in d else ""
    return f"mean {d['mean']} (min {d['min']}, max {d['max']}, sd {d['sd']}, {d['n']} readings{extra})"


def report_markdown(a, sess):
    """A readable report. The last section tells Claude (or a person) what to look at."""
    if a.get("empty"):
        return "# RobotDog session report\n\nNo readings were recorded.\n"
    L = ["# RobotDog session report", "",
         f"- Folder: `{sess.rel()}`", f"- Started: {now_iso(sess.started)}",
         f"- Length: {a['duration_s']} s, {a['samples']} readings, connected {a['connected_pct']}% of the time",
         f"- Firmware: {', '.join(a['firmware']) or 'unknown'}",
         f"- Link drops: {a['link_drops']}, dog restarts: {a['reboots']}",
         f"- Reply time (ms): {fmt(a['latency_ms'])}",
         f"- Motors on for {a['armed_s']} s, moving for {a['moving_s']} s", "",
         "## Sensor health (percent of readings NOT OK)", "",
         f"- Motion sensor {a['faults_pct']['imu']}%, face screen {a['faults_pct']['oled']}%, servo driver {a['faults_pct']['pca']}%",
         f"- Tipped-over readings: {a['tipped_samples']}", f"- Chip temperature (C): {fmt(a['temp_c'])}",
         f"- Heading drift while still: {a.get('heading_drift_deg_per_min', 'not enough still time')} deg/min", "",
         "## What each pose did to the body (motion-sensor tilt, motors on, not moving)", "",
         "| Pose | Seconds | Legs sent FL/FR/BL/BR | Nose up/down mean | Change vs stand | Lean mean | Change vs stand |",
         "|---|---|---|---|---|---|---|"]
    for p, d in sorted(a["tilt_by_pose"].items()):
        n, l = d["nose_up_down"] or {}, d["lean"] or {}
        L.append(f"| {p} | {d['seconds']} | {'/'.join(map(str, d['legs_sent']))} | {n.get('mean')} | "
                 f"{d.get('nose_change_vs_stand', '-')} | {l.get('mean')} | {d.get('lean_change_vs_stand', '-')} |")
    L += ["", "A pose that sends big leg angles but barely changes the tilt did not really happen on the body "
          "(a leg that is stuck, weak, slipping on its spline, or blocked).", "",
          "## Commands and timing (commands sent from the ground station)", "",
          f"Counts: {a['commands'] or 'none'}", "", "| Time | Command | Started moving after (s) | Moved for (s) | Result |",
          "|---|---|---|---|---|"]
    for t in a["command_timing"]:
        L.append(f"| {t['time'][11:19]} | {t['command']} | {t['start_s']} | {t['moving_s']} | {t['result']} |")
    L += ["", "## Last messages from the dog", ""] + [f"- {m}" for m in a["dog_messages"]] + [
        "", "## For Claude", "",
        "Read session.json, this report, events.jsonl, calibration.jsonl and telemetry.csv in this folder. "
        "Look for: poses whose tilt does not change as expected; commands that did not move; sensor or link faults; "
        "calibration that limits reach; heading drift; timing problems. Suggest design, firmware, calibration and "
        "dashboard changes, and say which findings are measured and which are guesses.", ""]
    return "\n".join(L)


def make_handler(sess, args):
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
            """Pass a request through to the dog and its answer back; log commands."""
            u = urllib.parse.urlparse(self.path)
            q = urllib.parse.parse_qs(u.query)
            if u.path in CONTROL_PATHS and not self.local() and not args.share_control:
                if u.path != "/cal" or "save" in q or "reload" in q:
                    self.send_json({"event": "View only: control the dog from the ground-station laptop."}, 403)
                    return
            try:
                with urllib.request.urlopen(f"http://{args.dog}{self.path}", timeout=2) as r:
                    body, ctype = r.read(), r.headers.get("Content-Type", "application/octet-stream")
                who = "" if self.local() else self.client_address[0]
                if u.path == "/cmd":
                    c = q.get("c", [""])[0]
                    reply = ""
                    try:
                        reply = json.loads(body).get("event", "")
                    except ValueError:
                        pass
                    sess.note("command", f"Command sent: {c}" + (f" (from {who})" if who else ""), command=c, reply=reply, source=who or "laptop")
                elif u.path in ("/calset", "/calswing") or (u.path == "/cal" and ("save" in q or "reload" in q)):
                    sess.note("calibration-action", f"Calibration: {u.path[1:]} {u.query}", source=who or "laptop")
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
                with sess.lock:
                    hist = [h for h in sess.history if h["time"] > since]
                    events = [e for e in sess.events if e["t"] > since]
                    latest = dict(sess.latest)
                self.send_json({"latest": latest, "history": hist, "events": events, "folder": sess.rel(),
                                "dog": args.dog, "control": self.local() or args.share_control, "now": time.time(),
                                "cal": sess.cal})
            elif u.path == "/api/analysis":
                self.send_json(sess.analyze())
            elif u.path == "/api/report":
                text = sess.make_report()
                sess.note("report", f"Report written: {sess.rel('report.md')}")
                self.send(200, text.encode("utf-8"), "text/markdown; charset=utf-8")
            elif u.path == "/api/csv":
                with open(sess.path("telemetry.csv"), "rb") as f:
                    self.send(200, f.read(), "text/csv")
            elif u.path == "/api/events":
                with open(sess.path("events.jsonl"), "rb") as f:
                    self.send(200, f.read(), "application/x-ndjson")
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
    sess = Session(args)
    threading.Thread(target=sess.run, daemon=True).start()
    host = "0.0.0.0" if (args.share or args.share_control) else "127.0.0.1"
    server = ThreadingHTTPServer((host, args.port), make_handler(sess, args))
    print(f"RobotDog ground station: open http://localhost:{args.port}")
    print(f"Talking to the dog at {args.dog}. Recording to {sess.rel()}")
    if host == "0.0.0.0":
        print("Other computers can open http://<this laptop's address>:%d (%s)." %
              (args.port, "they can control the dog" if args.share_control else "view only"))
    print("Press Ctrl+C to stop; a report is written when it stops.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        sess.make_report()
        print(f"Stopped. Report: {sess.rel('report.md')}")


if __name__ == "__main__":
    main()
