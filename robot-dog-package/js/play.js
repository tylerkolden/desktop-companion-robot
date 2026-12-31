// The Play page: draws the simulated dog, shows its phone page, and connects the buttons to robot.js.
{
const $ = id => document.getElementById(id), { Dog, LEG, footPoints } = RobotDog;
const unpack = async (s, zip) => { const b = Uint8Array.from(atob(s), c => c.charCodeAt(0)); return zip ? new Uint8Array(await new Response(new Blob([b]).stream().pipeThrough(new DecompressionStream('deflate'))).arrayBuffer()) : b; };
const el = (t, x, a = {}) => { const e = document.createElement(t); if (x != null) e.textContent = x; Object.assign(e, a); return e; };
const say = (a, b) => { $('say').children[0].textContent = a; $('say').children[1].textContent = b; };
let dog, phoneOn = true, tellUntil = 0;

const SCENES = [['fixed', 'Healthy dog', 'All motors work and the updated program is loaded. The legs are set up with your numbers from 11 December.'],
  ['dec11', 'Your dog on 11 December', 'The program that is on the real dog, and a dead front-left motor. Full sweep does nothing here either.'],
  ['newmotor', 'New front-left motor', 'The motor is replaced, but its straight-down number is wrong. Calibrate it on the phone page.'],
  ['blank', 'Brand-new brain', 'No calibration saved. Every leg goes to the wrong place until you set it up.'],
  ['battery', 'On the new battery', 'The design you have not built yet. Watch the volts drop while it walks.']];
const TRIES = [['Is the leg really broken?', 'dec11', 'Press Motors on, then stand, then sit. Which leg never moves? Look at the motor table: is the brain sending it a signal?', 'A signal with no movement means the motor or its cable, not the program. That is how you find a dead motor.'],
  ['Find the Full sweep bug', 'dec11', 'Motors on, stand, wait 2 seconds. Open Calibrate legs and press Full sweep on front right. Then load Healthy dog and do it again.', 'The old program read the clock too early, so the sweep ended the moment it started. The update fixes it.'],
  ['What if the phone walks away?', 'fixed', 'Motors on, stand, then press Put phone away and count to four. Try the same with Your dog on 11 December.', 'The updated program turns the motors off. The old one was meant to, but never did.'],
  ['Calibrate a new motor', 'newmotor', 'Motors on, stand. Front left leans. Open Calibrate legs, move its slider until the leg points straight down, then check Swing fwd and press Save.', 'You just did the real job. A saved number survives the Restart button; an unsaved one does not.'],
  ['Why does a stuck leg matter?', 'battery', 'Motors on, stand. Press Hold on all four legs, then lie. Watch the battery amps.', 'A stuck motor pulls about seven times as much as one holding still. Keep going and the power board overheats.'],
  ['When is the battery low?', 'battery', 'Slide the charge to 45%. Motors on, stand, walk. Read the volts and the phone page. Then try 80%.', 'Walking pulls the volts down, so the dog can say LOW with charge left. We will tune that number on the real dog.'],
  ['Tip it over', 'fixed', 'Motors on, stand, then press Tip on its side.', 'The motion sensor feels gravity sideways and stops the motors in under half a second.'],
  ['Unplug something', 'fixed', 'Motors on, stand, then unplug the motor board. Plug it back in and wait 2 seconds.', 'The program notices, stops, and finds the board again by itself. The motors stay off until you say so.']];

// ---- phone: the page comes out of the program itself ----
const SHIM = '<script>(()=>{let n=0;const w={};addEventListener("message",e=>{const r=w[e.data.id];if(!r)return;delete w[e.data.id];e.data.body?r[0](new Response(e.data.body,{status:e.data.status})):r[1](new TypeError("no dog"))});window.fetch=u=>new Promise((a,b)=>{w[++n]=[a,b];parent.postMessage({dog:1,id:n,url:String(u)},"*")});try{localStorage.tm}catch(e){Object.defineProperty(window,"localStorage",{value:{}})}})()<\/script>';
let loading = false;
async function openPhone() {
  if (loading) return; loading = true; let r = null;
  while (phoneOn && !(r = await dog.ask('/'))) await new Promise(f => setTimeout(f, 300));
  loading = false; if (!phoneOn || !r) return;
  $('phone').srcdoc = new TextDecoder().decode(r.body).replace('<head>', '<head>' + SHIM);
}
addEventListener('message', async e => {
  if (!e.data || !e.data.dog || e.source !== $('phone').contentWindow) return;
  const r = await dog.ask(e.data.url); e.source?.postMessage({ id: e.data.id, status: r?.status, body: r?.body.buffer }, '*');
});
function phone(on) { phoneOn = on; $('away').textContent = on ? 'Put phone away' : 'Pick phone up'; if (on) openPhone(); else $('phone').srcdoc = '<body style="background:#111;color:#998;font:16px system-ui;display:grid;place-items:center;height:90vh">Phone is away</body>'; }

// ---- controls ----
const press = (b, on) => b.setAttribute('aria-pressed', !!on);
function scene(k) {
  dog.scene(k); for (const b of $('scenes').children) press(b, b.dataset.k === k); const s = SCENES.find(s => s[0] === k); tell(s[1], s[2], 9);
  $('pitch').value = $('roll').value = 0; $('charge').value = dog.charge; shown = ''; phone(true); sync();
}
const tell = (a, b, sec = 5) => { say(a, b); tellUntil = performance.now() + sec * 1000; };
function sync() {
  press($('wall'), dog.supply === 'wall'); press($('batt'), dog.supply === 'battery'); press($('sw'), dog.sw); $('sw').textContent = 'Switch is ' + (dog.sw ? 'ON' : 'OFF'); $('sw').disabled = dog.supply === 'wall';
  for (const b of $('cables').children) { press(b, !dog.parts[b.dataset.p]); b.textContent = (dog.parts[b.dataset.p] ? 'Unplug ' : 'Plug in ') + b.dataset.n; }
  for (const b of document.querySelectorAll('[data-hold]')) { press(b, dog.motor[b.dataset.hold].held); b.textContent = dog.motor[b.dataset.hold].held ? 'Let go' : 'Hold'; }
  press($('side'), dog.hand.roll > 60); $('side').textContent = dog.hand.roll > 60 ? 'Set it upright' : 'Tip on its side'; $('prog').value = dog.program;
}
let shown = '';
function gauges() {
  const bar = (id, v, max, lim) => { $(id).firstElementChild.style.width = Math.min(100, v / max * 100) + '%'; $(id).classList.toggle('over', lim && v > lim); };
  const b = dog.supply === 'battery'; $('mA').textContent = dog.motorA.toFixed(1) + ' A'; bar('mB', dog.motorA, 5, 2); $('bA').textContent = b ? dog.battA.toFixed(1) + ' A' : 'not used'; bar('bB', dog.battA, 7, 4);
  $('bV').textContent = b ? dog.volts.toFixed(2) + ' V' : '5.0 V from the wall'; $('chO').textContent = Math.round(dog.charge) + '%';
  dog.motor.forEach((m, i) => { const r = $('ch').rows[i + 1].cells, p = dog.pulse(i), w = dog.want(i); r[1].textContent = p ? p + ' us' : 'off'; r[2].textContent = w == null ? '–' : Math.round(w) + '°'; r[3].textContent = Math.round(m.deg) + '°'; });
  if (dog.log !== shown) { const l = $('log'), end = l.scrollTop + l.clientHeight > l.scrollHeight - 40; l.textContent = shown = dog.log; if (end) l.scrollTop = 1e9; }
  if (performance.now() < tellUntil) return;
  const stuck = dog.motor.some(m => m.amps > .5), moving = dog.motor.some(m => m.speed > 12);
  if (!dog.powered) dog.why ? say('Power cut', dog.why) : say('Switched off', 'No electricity, so no brain, no face and no motors.');
  else if (stuck) say('A motor is stuck', 'It pushes as hard as it can and gets nowhere. This is when it pulls the most current.');
  else if (dog.hand.roll > 60) say('On its side', 'The motion sensor says down is sideways now, so the program keeps the motors off.');
  else if (moving) say('Moving', 'The program sends each motor a new pulse 50 times a second. The motor chases it.');
  else if (dog.motor.some((m, i) => i < 4 && dog.pulse(i))) say('Holding still', 'The pulses keep coming, so each motor holds its angle.');
  else say('Motors are off', 'Press Motors on in the phone, then pick a pose. Drag the dog to look around it.');
}
function controls() {
  SCENES.forEach(s => $('scenes').append(el('button', s[1], { onclick: () => scene(s[0]) }))); [...$('scenes').children].forEach((b, i) => b.dataset.k = SCENES[i][0]);
  TRIES.forEach(t => { const d = el('div'), w = el('p', t[3], { hidden: true }), v = el('button', 'What happened?', { onclick: () => { w.hidden = !w.hidden; } }), b = el('button', 'Set it up', { onclick: () => { scene(t[1]); $('play').scrollIntoView({ behavior: 'smooth' }); } }), r = el('div', null, { className: 'btns' }); r.append(b, v); w.style.marginTop = '8px'; d.append(el('h3', t[0]), el('p', t[2]), r, w); $('tries').append(d); });
  LEG.forEach((n, i) => { const r = $('ch').insertRow(); r.append(el('td', n)); for (let k = 0; k < 3; k++) r.insertCell(); const c = r.insertCell(), b = el('button', 'Hold'); b.dataset.hold = i; b.onclick = () => { dog.motor[i].held = !dog.motor[i].held; sync(); }; c.append(b); });
  for (const [p, n] of [['pca', 'motor board'], ['imu', 'motion sensor'], ['oled', 'screen']]) { const b = el('button'); b.dataset.p = p; b.dataset.n = n; b.onclick = () => { dog.parts[p] = !dog.parts[p]; sync(); }; $('cables').append(b); }
  $('pat').onclick = () => { dog.pat(); tell('Pat!', 'The sensor feels a jolt. If the dog has been still for a moment, it gets happy.', 3); };
  $('left').onclick = () => dog.turn(45); $('right').onclick = () => dog.turn(-45);
  $('side').onclick = () => { dog.hand.roll = dog.hand.roll > 60 ? 0 : 90; $('roll').value = Math.min(45, dog.hand.roll); sync(); };
  $('pitch').oninput = e => dog.hand.pitch = +e.target.value; $('roll').oninput = e => { dog.hand.roll = +e.target.value; sync(); };
  const supply = s => { if (dog.supply === s) return; dog.off(); dog.supply = s; dog.why = ''; dog.volts = s === 'battery' ? 3.8 : 0; dog.tick(.01); sync(); };
  $('wall').onclick = () => supply('wall'); $('batt').onclick = () => supply('battery'); $('sw').onclick = () => { dog.sw = !dog.sw; dog.why = ''; sync(); };
  $('charge').oninput = e => { dog.charge = +e.target.value; };
  $('prog').onchange = e => { dog.restart(e.target.value); phone(true); }; $('reset').onclick = () => { dog.restart(); tell('Restarted', 'The program starts again from the top. Only what was saved to flash memory is remembered.'); };
  $('away').onclick = () => phone(!phoneOn);
  $('usb').onsubmit = e => { e.preventDefault(); const i = $('cmd'); if (i.value.trim()) { dog.log += '> ' + i.value + '\n'; dog.type(i.value.trim()); } i.value = ''; $('log').scrollTop = 1e9; };
}

// ---- 3D ----
let draw3d = () => {};
async function scene3d() {
  const N = { shaft_x: 45, shaft_z: 15, leg_out_y: 43.9, ear_x: 42, ear_z: 99, tail_z: 23.1, tail_x: -83.2 }, FUR = 0xf0c27a, CREAM = 0xfff2db, BROWN = 0x7a4a24;
  // key, print file, colour, how far it moves when pulled apart
  const P = [['body', 'dog-body-v9', 0x4a4a4f, [0, 0, 0]], ['brk', 'dog-power-bracket-v3', 0xf6b26b, [46, 0, 0]], ['deck', 'dog-deck-v9', 0xd9c48a, [0, 0, 40]], ['shell', 'dog-shell-v5', FUR, [0, 0, 105]], ['spot', 'dog-spot-v1', BROWN, [0, 26, 105]], ['chin', 'dog-head-v4-chin', 0xd9c48a, [0, 0, 128]], ['head', 'dog-head-v4-shell', FUR, [0, 0, 158]], ['face', 'dog-head-v4-face', 0xf6d39a, [44, 0, 158]], ['ear', 'dog-ears-v3-left', BROWN, [0, 34, 158]], ['leg', 'leg-v8', CREAM, [0, 34, 0]], ['tail', 'dog-tail-v1', FUR, [-36, 0, 0]]];
  const NAME = { body: ['Body V9', 'Holds the four leg motors, the tail motor and the motion sensor.'], brk: ['Power bracket V3', 'Holds the charger and the switch, facing down where nobody sees them.'], deck: ['Top plate V9', 'Carries the battery, motor board, brain, red block and power board.'], shell: ['Body cover V5', 'The round puppy body. Three screws; it lifts straight up.'], spot: ['Puppy spot', 'Hides the hole that lets you plug in the code cable.'], chin: ['Head mount V4', 'Joins the head to the cover. The ears screw into it.'], head: ['Head V4', 'The screen slides in from the front.'], face: ['Face plate V4', 'Holds the screen in with two screws.'], ear: ['Ear V3', 'Its hub goes through the head and keeps the head on.'], leg: ['Leg V8', 'Print four. Each screws to a motor horn.'], tail: ['Tail V1', 'Screws to the tail motor like a leg.'],
    batt: ['Battery and holder', 'One round 18650 cell, held by springs under four hooks.'], boost: ['5 V power board', 'Lifts the battery to a steady 5 volts for the motors.'], chg: ['USB-C charger', 'Fills the battery. Its port faces down.'], sw: ['Slide switch', 'Cuts the battery off from the dog.'], pca: ['Motor board (PCA9685)', 'Makes the pulses for all five motors.'], xiao: ['Brain (XIAO ESP32C3)', 'Runs the Dog program and makes the RobotDog Wi-Fi.'], red: ['Red wiring block', 'Shares 3.3 V, ground, SDA and SCL between the parts.'], imu: ['Motion sensor (MPU6050)', 'Feels tilt, turns and taps.'], oled: ['Screen', 'The dog\'s face, 128 by 64 dots.'], servo: ['SG90 motor', 'Turns to the angle its pulse asks for. It cannot tell the brain where it is.'] };
  const stage = $('stage'), ren = new THREE.WebGLRenderer({ antialias: true, alpha: true }); ren.setPixelRatio(Math.min(devicePixelRatio, 2)); ren.shadowMap.enabled = true; ren.shadowMap.type = THREE.PCFSoftShadowMap; stage.prepend(ren.domElement); ren.domElement.setAttribute('aria-label', '3D simulated robot dog');
  const sc = new THREE.Scene(), cam = new THREE.PerspectiveCamera(35, 1, 1, 5000); sc.add(new THREE.HemisphereLight(0xfff6e8, 0x8a6a50, 1.6));
  const sun = new THREE.DirectionalLight(0xffffff, 2.2); sun.position.set(160, 320, 220); sun.castShadow = true; Object.assign(sun.shadow.camera, { left: -220, right: 220, top: 220, bottom: -220, near: 10, far: 900 }); sun.shadow.mapSize.set(2048, 2048); sun.shadow.bias = -5e-4; sc.add(sun);
  const fill = new THREE.DirectionalLight(0xffe0c0, .8); fill.position.set(-200, 120, -180); sc.add(fill);
  const floor = new THREE.Mesh(new THREE.CircleGeometry(420, 64), new THREE.ShadowMaterial({ opacity: .2 })); floor.rotation.x = -Math.PI / 2; floor.receiveShadow = true; sc.add(floor);
  const world = new THREE.Group(); world.rotation.x = -Math.PI / 2; sc.add(world); const body = new THREE.Group(); body.rotation.order = 'ZYX'; world.add(body);
  const R = Math.PI / 180, M4 = () => new THREE.Matrix4(), T = (x, y, z) => M4().makeTranslation(x, y, z), RX = d => M4().makeRotationX(d * R), RY = d => M4().makeRotationY(d * R), RZ = d => M4().makeRotationZ(d * R), MY = s => M4().makeScale(1, s, 1), mul = (...m) => m.reduce((a, b) => a.multiply(b), M4());
  const TAIL = M4().set(0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1), LEGS = [[1, 1], [1, -1], [-1, 1], [-1, -1]];
  async function mesh(d) {          // smooth over gentle bends, keep edges sharp
    const b = (await unpack(d.b, true)).buffer, q = new Uint16Array(b, 0, d.nv * 3), ix = new Uint32Array(b.slice(d.nv * 6)), v = new Float32Array(d.nv * 3); for (let i = 0; i < v.length; i++) v[i] = q[i] / 100 + d.lo[i % 3];
    const nt = ix.length / 3, fn = new Float32Array(nt * 3), ar = new Float32Array(nt), at = Array.from({ length: d.nv }, () => []), A = new THREE.Vector3(), B = new THREE.Vector3(), C = new THREE.Vector3();
    for (let f = 0; f < nt; f++) { A.fromArray(v, ix[f * 3] * 3); B.fromArray(v, ix[f * 3 + 1] * 3).sub(A); C.fromArray(v, ix[f * 3 + 2] * 3).sub(A); B.cross(C); ar[f] = B.length(); B.normalize().toArray(fn, f * 3); for (let k = 0; k < 3; k++) at[ix[f * 3 + k]].push(f); }
    const pos = new Float32Array(nt * 9), nor = new Float32Array(nt * 9), lim = Math.cos(28 * R);
    for (let c = 0; c < nt * 3; c++) { const f = c / 3 | 0, i = ix[c]; let x = 0, y = 0, z = 0; for (const g of at[i]) if (fn[f * 3] * fn[g * 3] + fn[f * 3 + 1] * fn[g * 3 + 1] + fn[f * 3 + 2] * fn[g * 3 + 2] >= lim) { x += fn[g * 3] * ar[g]; y += fn[g * 3 + 1] * ar[g]; z += fn[g * 3 + 2] * ar[g]; } const l = Math.hypot(x, y, z) || 1; pos.set([v[i * 3], v[i * 3 + 1], v[i * 3 + 2]], c * 3); nor.set([x / l, y / l, z / l], c * 3); }
    const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.BufferAttribute(pos, 3)); g.setAttribute('normal', new THREE.BufferAttribute(nor, 3)); return { g, v };
  }
  const inst = []; let n = 0;
  await Promise.all(P.map(async ([k, f, c, ex]) => {
    const G = await mesh(DOG_PARTS[f]); $('load').textContent = `Unpacking the printed parts… ${++n} of ${P.length}`;
    const add = (side, i) => { const m = new THREE.Mesh(G.g, new THREE.MeshStandardMaterial({ color: c, roughness: .62, transparent: true, side: THREE.DoubleSide })); m.castShadow = m.receiveShadow = true; m.matrixAutoUpdate = false; m.userData.key = k; body.add(m); const pts = []; for (let j = 0; j < G.v.length; j += 27) pts.push(new THREE.Vector3(G.v[j], G.v[j + 1], G.v[j + 2])); inst.push({ k, side, i, m, ex, pts }); };
    if (k === 'leg') LEGS.forEach((l, i) => add(l, i)); else if (k === 'ear') { add(1); add(-1); } else add(1);
  }));
  // the bought parts, as plain blocks (sizes from the makers' drawings)
  const bits = []; const solid = (g, c, at, key, ex) => { const m = new THREE.Mesh(g, new THREE.MeshStandardMaterial({ color: c, roughness: .45 })); m.position.set(...at); m.userData = { key, at, ex }; m.castShadow = true; body.add(m); bits.push(m); return m; };
  const B = (x, y, z, w, d, h, c, key, ex = [0, 0, 62]) => solid(new THREE.BoxGeometry(w, d, h), c, [x + w / 2, y + d / 2, z + h / 2], key, ex);
  B(-58, -27.5, 35.2, 77, 20.6, 1.5, 0x2b2b30, 'batt'); B(-58, -27.5, 35.2, 2, 20.6, 14.9, 0x2b2b30, 'batt'); B(17, -27.5, 35.2, 2, 20.6, 14.9, 0x2b2b30, 'batt');
  { const g = new THREE.CylinderGeometry(9.35, 9.35, 66, 40); g.rotateZ(Math.PI / 2); solid(g, 0x2fa66a, [-20.7, -17.2, 44.5], 'batt', [0, 0, 62]); const t = new THREE.CylinderGeometry(3.4, 3.4, 2.4, 24); t.rotateZ(Math.PI / 2); solid(t, 0xd9dde0, [13.5, -17.2, 44.5], 'batt', [0, 0, 62]); }
  B(50.7, 8.7, 33, 1.6, 15.3, 15.3, 0x1b6b3a, 'boost'); B(52.3, 12.6, 37, 4, 7.5, 7.5, 0x55585c, 'boost'); B(63.3, -19.4, 6.7, 1.6, 19, 22.9, 0x20262e, 'chg', [70, 0, 0]); B(64, -14.4, 5.6, 4.2, 9, 7.9, 0xc9ccd0, 'chg', [70, 0, 0]); B(62.6, 2.25, 7.1, 6.6, 12.7, 6.3, 0x9c2430, 'sw', [70, 0, 0]);
  LEGS.forEach(([x, y]) => B(x * 39.4 - 11.3, y > 0 ? 4 : -26.7, 8.75, 22.6, 22.7, 12.5, 0x3d63c9, 'servo', [0, 0, 0])); B(-74.5, -6.1, 6.25, 22.7, 12.2, 22.5, 0x3d63c9, 'servo', [0, 0, 0]); B(-10.5, -8, 6, 21, 16, 1.6, 0x24408a, 'imu', [0, 0, 0]);
  B(-46, -4.8, 36, 62.5, 25.4, 1.6, 0x1f3a7a, 'pca'); B(-40, -4.4, 37.6, 45, 7.6, 10, 0x222226, 'pca'); B(-20, 12.5, 37.6, 10.5, 8, 9, 0x1f9d55, 'pca'); B(28.3, 3, 44, 17.8, 21, 1.2, 0x2c7a4b, 'xiao'); B(24, -22.25, 34.5, 22, 16.5, 10.5, 0xd33a2c, 'red'); B(69, -14.8, 70, 4, 29.6, 28.4, 0x1b2a52, 'oled', [26, 0, 158]);
  // the face: exactly what the program drew on its screen
  const fc = el('canvas', null, { width: 128, height: 64 }), fx = fc.getContext('2d'), im = fx.createImageData(128, 64), ft = new THREE.CanvasTexture(fc); ft.magFilter = THREE.NearestFilter; const plane = new THREE.Mesh(new THREE.PlaneGeometry(23.5, 12.8), new THREE.MeshBasicMaterial({ map: ft })); plane.matrixAutoUpdate = false; body.add(plane);
  const lens = new THREE.Mesh(new THREE.PlaneGeometry(26, 19.5), new THREE.MeshBasicMaterial({ color: 0x05070c })); lens.matrixAutoUpdate = false; body.add(lens); let faceKey = '';
  function face() { const s = dog.screen(), k = s ? s.join() : ''; if (k === faceKey) return; faceKey = k; for (let i = 0; i < 8192; i++) { const on = s && s[i >> 3] & (128 >> (i & 7)); im.data.set(on ? [126, 232, 255, 255] : [5, 7, 12, 255], i * 4); } fx.putImageData(im, 0, 0); ft.needsUpdate = true; }
  const place = o => { const k = o.k, s = o.side, e = apart; const d = T(o.ex[0] * e, (k === 'leg' ? s[1] : k === 'ear' ? s : 1) * o.ex[1] * e, o.ex[2] * e); let m = M4(); if (k === 'deck') m = T(0, 0, 30); if (k === 'face') m = mul(RY(90), T(0, 0, 73)); if (k === 'ear') m = mul(MY(s), T(N.ear_x, 31.1, N.ear_z), RX(90), RZ(-10)); if (k === 'leg') m = mul(MY(s[1]), T(s[0] * N.shaft_x, N.leg_out_y, N.shaft_z), RX(90), RZ(dog.motor[o.i].deg)); if (k === 'tail') m = mul(T(0, 0, N.tail_z), RX(dog.motor[4].deg), T(N.tail_x - 8.5, 0, 0), TAIL); return d.multiply(m); };
  // look around
  let az = .72, pol = 1.18, dist = 470, view = 'dog', apart = 0, apartTo = 0, held = new Map(), gap = 0, moved = 0; const c = ren.domElement;
  c.onpointerdown = e => { held.set(e.pointerId, [e.clientX, e.clientY]); c.setPointerCapture(e.pointerId); moved = 0; gap = 0; };
  c.onpointermove = e => { const p = held.get(e.pointerId); if (!p) return; const dx = e.clientX - p[0], dy = e.clientY - p[1]; moved += Math.abs(dx) + Math.abs(dy); held.set(e.pointerId, [e.clientX, e.clientY]); if (held.size === 1) { az -= dx / 160; pol = Math.max(.15, Math.min(2.7, pol - dy / 160)); } else { const [a, b] = [...held.values()], g = Math.hypot(a[0] - b[0], a[1] - b[1]); if (gap) dist = Math.max(170, Math.min(1100, dist * gap / g)); gap = g; } };
  c.onpointerup = c.onpointercancel = e => { held.delete(e.pointerId); gap = 0; if (moved < 6 && e.type === 'pointerup') tap(e); }; c.addEventListener('wheel', e => { e.preventDefault(); dist = Math.max(170, Math.min(1100, dist * Math.exp(e.deltaY / 900))); }, { passive: false });
  const ray = new THREE.Raycaster(); function tap(e) { const r = c.getBoundingClientRect(); ray.setFromCamera(new THREE.Vector2((e.clientX - r.left) / r.width * 2 - 1, 1 - (e.clientY - r.top) / r.height * 2), cam); const pick = [...bits, ...inst.map(o => o.m)].filter(m => m.visible && (view !== 'xray' || !inst.some(o => o.m === m && o.m.material.opacity < .3))); const h = ray.intersectObjects(pick)[0]; if (h) tell(...NAME[h.object.userData.key], 7); }
  function setView(v) { view = v; for (const b of $('views').children) press(b, b.dataset.v === v); apartTo = v === 'apart' ? 1 : 0; if (v === 'apart') dist = Math.max(dist, 820); else if (dist > 700) dist = 470; for (const o of inst) { const skin = ['shell', 'spot', 'chin', 'head', 'face', 'ear'].includes(o.k), op = v === 'xray' ? (skin ? .16 : o.k === 'deck' || o.k === 'leg' ? .5 : .8) : 1; o.m.visible = !(v === 'inside' && skin); o.m.material.opacity = op; o.m.material.depthWrite = op > .7; o.m.renderOrder = op < 1 ? 2 : 0; o.m.castShadow = op > .3; } plane.visible = lens.visible = v !== 'inside'; for (const m of bits) if (m.userData.key === 'oled') m.visible = v !== 'inside'; }
  $('views').onclick = e => e.target.dataset.v && setView(e.target.dataset.v); setView('dog');
  const size = () => { const w = stage.clientWidth, h = stage.clientHeight; if (!w) return; ren.setSize(w, h, false); cam.aspect = w / h; cam.updateProjectionMatrix(); }, ro = new ResizeObserver(size); ro.observe(stage); size();
  const V = new THREE.Vector3(), Q = new THREE.Matrix4(); $('load').remove(); window.dogView = { set: (a, p, d) => { az = a; pol = p; dist = d; } };
  draw3d = () => {
    apart += (apartTo - apart) * .12; body.rotation.set(dog.roll * R, -dog.pitch * R, dog.yaw * R); body.position.set(0, 0, 0); body.updateMatrix(); let low = 1e9;
    for (const o of inst) { o.m.matrix.copy(place(o)); o.m.matrixWorldNeedsUpdate = true; if (!['chin', 'brk', 'deck', 'face', 'spot'].includes(o.k)) { Q.multiplyMatrices(body.matrix, o.m.matrix); for (const p of o.pts) { const z = V.copy(p).applyMatrix4(Q).z; if (z < low) low = z; } } }
    for (const m of bits) { const { at, ex } = m.userData; m.position.set(at[0] + ex[0] * apart, at[1] + ex[1] * apart, at[2] + ex[2] * apart); }
    const f = x => M4().makeBasis(new THREE.Vector3(0, 1, 0), new THREE.Vector3(0, 0, 1), new THREE.Vector3(1, 0, 0)).setPosition(x + 40 * apart, 0, 84 + 158 * apart); lens.matrix.copy(f(73.2)); plane.matrix.copy(f(73.5)); lens.matrixWorldNeedsUpdate = plane.matrixWorldNeedsUpdate = true; face();
    body.position.z = -low; const d = dist * Math.max(1, 1.05 / cam.aspect), ty = 58 + 70 * apart; cam.position.set(d * Math.sin(pol) * Math.cos(az), ty + d * Math.cos(pol), d * Math.sin(pol) * Math.sin(az)); cam.lookAt(0, ty - 8, 0); floor.visible = pol < 1.6; ren.render(sc, cam);
  };
}

async function main() {
  dog = window.dog = new Dog({ new: await unpack(DOG_PROGRAM.new, true), old: await unpack(DOG_PROGRAM.old, true) }); await dog.load(); controls(); scene('fixed');
  let last = performance.now(), tick = 0; const loop = t => { requestAnimationFrame(loop); const dt = t - last; last = t; if (!$('play').classList.contains('on')) return; dog.step(dt); draw3d(); if (++tick % 6 === 0) gauges(); }; requestAnimationFrame(loop);
  try { await scene3d(); } catch (e) { $('load').textContent = 'The 3D view could not start here (' + e.message + '). The phone, monitor and gauges still work.'; }
}
main().catch(e => { $('load').textContent = 'The dog program could not start in this browser: ' + e.message; });
}
