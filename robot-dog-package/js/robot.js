// The dog without the dog.
//   Emulator:  the real Dog program (Dog.ino + Web.ino), compiled for the browser, with stand-in parts.
//   Simulator: motors that turn, a body that rests on its paws, a motion sensor that feels it, a battery that sags.
// No page code in here, so test.mjs can run it too.
(function (root) {
  const LEG = ['front left', 'front right', 'back left', 'back right', 'tail'];
  // What the REAL dog's motors need, from the calibration saved on it on 11 December 2026.
  const SAVED = [[1480, -1], [1270, 1], [1910, 1], [2120, -1], [1500, 1]];
  const US_PER_DEG = 11.1;                      // from the one-leg bench test
  const SPEED = 400;                            // degrees per second, a typical SG90 with a light load
  const AMPS = { brain: .15, hold: .1, move: .3, stuck: .7 };   // at 5 V, typical SG90 numbers, NOT measured on this dog
  const LOSS = .14, BOOST = .9;                 // ohms in battery + holder + fuse + switch + wire; converter efficiency
  // Battery voltage at rest against charge. Half and nearly full match the currents in FINAL-DESIGN.md.
  const CELL = [[0, 2.8], [5, 3.1], [10, 3.25], [20, 3.38], [30, 3.47], [40, 3.54], [50, 3.6], [60, 3.7], [70, 3.81], [80, 3.93], [90, 4.08], [100, 4.2]];
  const G = 9.81, RAD = Math.PI / 180;
  const cellVolts = p => { for (let i = 1; i < CELL.length; i++) if (p <= CELL[i][0]) { const [a, u] = CELL[i - 1], [b, v] = CELL[i]; return u + (v - u) * (p - a) / (b - a); } return 4.2; };

  // Points that can touch the floor: [x forward, y left, z up] in mm, in the body's own frame.
  const BODY = [[-70, 26, 0], [-70, -26, 0], [60, 26, 0], [60, -26, 0], [73, 20, 4], [73, -20, 4]];
  const COM = [0, -2];
  function footPoints(deg) {
    const out = BODY.slice();
    for (let i = 0; i < 4; i++) {
      const sx = i < 2 ? 1 : -1, sy = i % 2 ? -1 : 1, a = deg[i] * RAD, c = Math.cos(a), s = Math.sin(a);
      // paw: a round end about 8 mm across its middle, 51 mm from the shaft; thigh: 16 mm radius around the shaft
      for (const [r, l] of [[8, 43], [16, 0]]) for (let k = -3; k <= 3; k++) {
        const b = k * 25 * RAD;
        out.push([sx * 45 + l * s + r * Math.sin(b), sy * 48, 15 - l * c - r * Math.cos(b)]);
      }
    }
    return out;
  }
  // The resting tilt: the floor touches from below and the weight sits over the touching points.
  // That is the plane under all the points that is highest at the balance point (a concave search).
  function rest(deg) {
    const P = footPoints(deg);
    const h = (p, q) => { let m = 1e9; for (const v of P) { const z = v[2] - p * (v[0] - COM[0]) - q * (v[1] - COM[1]); if (z < m) m = z; } return m; };
    const best = (f, a, b) => { for (let i = 0; i < 26; i++) { const u = a + (b - a) * .382, v = a + (b - a) * .618; if (f(u) < f(v)) a = u; else b = v; } return (a + b) / 2; };
    const p = best(p => h(p, best(q => h(p, q), -1, 1)), -1, 1), q = best(q => h(p, q), -1, 1);
    // floor plane z = p x + q y: nose-up is +pitch when the floor falls away toward the nose
    return { pitch: -Math.atan(p) / RAD, roll: -Math.atan(q) / RAD };
  }

  class Dog {
    constructor(bytes) {           // {new: Uint8Array, old: Uint8Array}
      this.bytes = bytes; this.modules = {}; this.program = 'new'; this.flash = {}; this.log = ''; this.queue = [];
      this.motor = SAVED.map(s => ({ centre: s[0], dir: s[1], dead: false, held: false, deg: 0, speed: 0, amps: 0 }));
      this.parts = { pca: true, imu: true, oled: true };
      this.supply = 'wall'; this.sw = true; this.charge = 80; this.volts = 0; this.battA = 0; this.motorA = 0; this.heat = 0; this.cutUntil = 0; this.why = '';
      this.hand = { pitch: 0, roll: 0 }; this.yaw = 0; this.yawTo = 0; this.jolt = 0; this.pitch = this.roll = 0; this.time = 0; this.owed = 0; this.live = false; this.restarts = 0;
      this.saveCalibration();
    }
    saveCalibration() { this.flash = {}; SAVED.forEach(([c, d], i) => { Object.assign(this.flash, { ['c' + i]: c, ['d' + i]: d, ['n' + i]: i < 4 ? -90 : -30, ['x' + i]: i < 4 ? 90 : 30, ['a' + i]: 500, ['b' + i]: 2500 }); }); }
    async load() { for (const k in this.bytes) this.modules[k] = await WebAssembly.compile(this.bytes[k]); this.start(); }
    get powered() { return this.supply === 'wall' || (this.sw && this.charge > 0 && this.time >= this.cutUntil); }
    start() {                      // power on: a fresh program, but flash memory is kept
      this.x = new WebAssembly.Instance(this.modules[this.program], {}).exports; const x = this.x; x._initialize();
      for (const k in this.flash) { this.write(k); x.flashPut(this.flash[k]); }
      this.live = true; this.log += this.log ? '\n--- the brain restarts ---\n' : ''; this.sense(0); x.boot(); this.clock = x.clockMs(); this.collect();
    }
    off() { if (!this.live) return; this.keepFlash(); this.live = false; this.queue.splice(0).forEach(r => r.done(null)); if (this.asked) { this.asked.done(null); this.asked = null; } }
    keepFlash() { const x = this.x; this.flash = {}; for (let i = 0; i < x.flashCount(); i++) this.flash[this.read(x.flashKey(i))] = x.flashValue(i); }
    restart(program) { if (this.live) this.off(); if (program) this.program = program; if (this.powered) this.start(); }
    write(s) { const m = new Uint8Array(this.x.memory.buffer), p = this.x.textIn(), b = new TextEncoder().encode(s).slice(0, 500); m.set(b, p); m[p + b.length] = 0; }
    read(p, n) { const m = new Uint8Array(this.x.memory.buffer); if (n == null) { n = 0; while (m[p + n]) n++; } return new TextDecoder().decode(m.slice(p, p + n)); }
    collect() { const n = this.x.logTake(); if (n) this.log = (this.log + this.read(this.x.logText(), n)).slice(-20000); }
    type(line) { if (this.live) for (const c of line + '\n') this.x.key(c.charCodeAt(0)); }
    ask(url) { return new Promise(done => { if (!this.live) return done(null); this.queue.push({ url, done }); }); }   // a phone asks the dog's web server
    pat() { this.jolt = .15; }
    turn(deg) { this.yawTo += deg; }
    sense(dt) {                    // tell the program what its parts would report
      const oldP = this.pitch, oldR = this.roll, r = rest(this.motor.map(m => m.deg)), k = dt ? 1 - Math.exp(-dt * 14) : 1;
      this.pitch += (r.pitch + this.hand.pitch - this.pitch) * k; this.roll += (r.roll + this.hand.roll - this.roll) * k;
      const oy = this.yaw, d = this.yawTo - this.yaw; this.yaw += Math.sign(d) * Math.min(Math.abs(d), 150 * dt);
      const rate = v => dt ? v / dt : 0, p = this.pitch * RAD, q = this.roll * RAD;
      this.jolt = Math.max(0, this.jolt - dt);
      // The sensor hangs upside down: its Z reads about -9.8 when the dog is upright.
      this.x.feel(G * Math.sin(p), G * Math.sin(q) * Math.cos(p), -G * Math.cos(p) * Math.cos(q) - (this.jolt > 0 ? 5 : 0),
        rate(this.roll - oldR), rate(this.pitch - oldP), -rate(this.yaw - oy), 26 + (this.supply === 'battery' ? 2 : 0));
      const batt = this.supply === 'battery';
      this.x.parts(+this.parts.pca, +this.parts.imu, +this.parts.oled, +batt, batt ? Math.round(this.volts * 1000) : 0);
    }
    pulse(i) { return this.live && this.parts.pca && this.powered ? this.x.pulse(i) : 0; }
    want(i) { const u = this.pulse(i), m = this.motor[i]; return u ? Math.max(i < 4 ? -95 : -60, Math.min(i < 4 ? 95 : 60, m.dir * (u - m.centre) / US_PER_DEG)) : null; }
    step(ms) { this.owed += Math.min(ms, 100); while (this.owed >= 10) { this.owed -= 10; this.tick(.01); } }
    tick(dt) {
      this.time += dt;
      if (this.powered && !this.live) { this.restarts++; this.start(); } else if (!this.powered && this.live) this.off();
      let sum = this.live && this.supply === 'battery' ? AMPS.brain : 0, legs = 0;
      this.motor.forEach((m, i) => {
        const w = this.want(i), was = m.deg; let a = 0;
        if (w != null && !m.dead) { const e = w - m.deg; if (m.held) a = Math.abs(e) > 3 ? AMPS.stuck : AMPS.hold; else { m.deg += Math.sign(e) * Math.min(Math.abs(e), SPEED * dt); a = AMPS.hold; } }
        m.speed += (Math.abs(m.deg - was) / dt - m.speed) * .12; if (a === AMPS.hold && m.speed > 12) a = AMPS.move; if (i === 4 && a === AMPS.hold) a = .02;
        m.amps += (a - m.amps) * .25; legs += m.amps;
      });
      this.motorA = legs; sum += legs;
      if (this.supply === 'battery') {
        const rest = cellVolts(this.charge), watts = sum * 5 / BOOST, root = Math.sqrt(Math.max(0, rest * rest - 4 * LOSS * watts));
        this.battA = sum ? (rest - root) / (2 * LOSS) : 0; this.volts = this.sw ? rest - this.battA * LOSS : 0;
        this.charge = Math.max(0, this.charge - this.battA * dt / 3600 / 3.4 * 100);
        this.heat = this.battA > 4 ? this.heat + dt * (this.battA - 4) : Math.max(0, this.heat - dt * .5);     // a guess: about 5 s at 5 A
        if (this.heat > 5) { this.heat = 0; this.cutUntil = this.time + 2.5; this.why = 'The 5 V power board got too hot and shut off. The brain lost power too, so it restarts with the motors off.'; }
      } else { this.battA = 0; this.volts = 0; }
      if (!this.live) return;
      this.sense(dt);
      if (!this.asked && this.queue.length) { this.asked = this.queue.shift(); this.write(this.asked.url); this.x.request(); }
      this.clock += dt * 1000; const behind = this.clock - this.x.clockMs(); if (behind > 0) this.x.run(Math.ceil(behind));   // slow jobs (drawing the face) make it run late, as on the chip
      if (this.asked && this.x.answered()) {
        const x = this.x, p = x.answer(), a = this.asked; this.asked = null;
        a.done({ status: x.answered(), type: this.read(x.answerType()), body: new Uint8Array(x.memory.buffer).slice(p, p + x.answerLen()) });
      }
      this.collect();
    }
    screen() { return this.live && this.parts.oled ? new Uint8Array(this.x.memory.buffer).slice(this.x.screen(), this.x.screen() + 1024) : null; }
    // Ready-made situations
    scene(k) {
      this.motor.forEach((m, i) => Object.assign(m, { centre: SAVED[i][0], dir: SAVED[i][1], dead: false, held: false, deg: 0, speed: 0 })); this.parts = { pca: true, imu: true, oled: true };
      this.hand = { pitch: 0, roll: 0 }; this.supply = 'wall'; this.sw = true; this.why = ''; this.cutUntil = 0; this.heat = 0; let prog = 'new';
      if (this.live) this.off(); this.saveCalibration(); this.log = '';
      if (k === 'dec11') { this.motor[0].dead = true; prog = 'old'; }
      if (k === 'newmotor') { this.motor[0].centre = 1630; }
      if (k === 'blank') this.flash = {};
      if (k === 'battery') { this.supply = 'battery'; this.charge = 80; this.volts = 3.9; }
      this.program = prog; this.start();
    }
  }
  root.RobotDog = { Dog, rest, footPoints, cellVolts, LEG, SAVED, AMPS };
})(typeof window === 'undefined' ? globalThis : window);
