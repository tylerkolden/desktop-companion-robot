// Checks the emulator and simulator: node test.mjs new.wasm old.wasm
import fs from 'fs'; import './robot.js';
const { Dog, rest } = globalThis.RobotDog, bytes = { new: fs.readFileSync(process.argv[2]), old: fs.readFileSync(process.argv[3]) };
let bad = 0; const ok = (n, c, x = '') => { console.log((c ? 'ok   ' : 'FAIL ') + n, x); if (!c) bad++; };
const dog = new Dog(bytes); await dog.load();
const go = s => { for (let t = 0; t < s; t += .02) dog.step(20); };
const web = async u => { const p = dog.ask(u); go(.04); const r = await p; if (!r) return {}; return r.type.includes('json') ? JSON.parse(new TextDecoder().decode(r.body)) : r; };
const cmd = c => web('/cmd?c=' + encodeURIComponent(c)); const deg = () => dog.motor.map(m => Math.round(m.deg));
const alive = async s => { for (let t = 0; t < s; t += 1) { if (dog.live) await web('/state').catch(() => 0); go(1); } };   // the page checks in while we wait
ok('boots with all parts OK', /OK\] MPU6050[\s\S]*OK\] OLED[\s\S]*OK\] PCA9685/.test(dog.log));
ok('phone page is served by the program', (await web('/')).body.length > 15000);
let s = await cmd('sit'); ok('refuses to move before Motors on', /Motors are off/.test(s.event) && dog.pulse(0) === 0, s.event);
await cmd('motors on'); await cmd('stand'); go(1.5); ok('stand: all legs straight down', deg().every(d => Math.abs(d) < 2), deg());
await cmd('sit'); go(1.5); ok('sit: back legs forward, limited by back-left reach (53)', deg()[2] > 50 && deg()[2] < 55 && Math.abs(deg()[2] - deg()[3]) < 3, deg());
s = await web('/state'); ok('sit: nose points up, and the sensor sees it', dog.pitch > 5 && Math.abs(s.tx - dog.pitch) < 3, `${dog.pitch.toFixed(1)} / ${s.tx}`);
await cmd('walk'); go(1.6); let lo = 9, hi = -9; for (let i = 0; i < 200; i++) { dog.step(20); if (i % 40 === 0) dog.ask('/state'); lo = Math.min(lo, dog.motor[0].deg); hi = Math.max(hi, dog.motor[0].deg); } ok('walk swings about 22 each way', hi > 20 && lo < -20, `${lo.toFixed(0)}..${hi.toFixed(0)}`);
await alive(12); ok('walk ends by itself', /Trick done/.test((await web('/state')).event));
await cmd('stop'); go(.1); ok('stop: every output off', [0, 1, 2, 3, 4].every(i => dog.pulse(i) === 0));
async function sweep() { await cmd('motors on'); await cmd('stand'); go(1.5); const r = await web('/calswing?full=1&ch=1'); let lo = 0, hi = 0; for (let i = 0; i < 230; i++) { dog.step(20); if (i % 40 === 0) dog.ask('/state'); lo = Math.min(lo, dog.motor[1].deg); hi = Math.max(hi, dog.motor[1].deg); } return [Math.round(lo), Math.round(hi), r.event]; }
let w = await sweep(); ok('new program: Full sweep reaches both ends', w[0] < -60 && w[1] > 85, w);
await cmd('stand'); go(5); ok('new program: phone gone 4 s, motors off', dog.pulse(1) === 0 && /stopped checking in/.test(dog.log));
await cmd('motors on'); await cmd('stand'); go(1); dog.hand.roll = 90; go(1.5); ok('tipped over: motors off', dog.pulse(1) === 0 && /TIPPED OVER/.test(dog.log)); dog.hand.roll = 0; go(3);
await cmd('motors on'); await cmd('stand'); await alive(3); dog.pat(); await alive(1); s = await web('/state'); ok('pat: happy', s.mood.toLowerCase() === 'happy', s.mood); await cmd('stop'); go(4);
dog.turn(90); go(1.5); s = await web('/state'); ok('turn: heading follows', Math.abs(s.hd - 90) < 12, s.hd);
dog.parts.imu = false; go(1); ok('sensor unplugged is noticed', !(await web('/state')).imu); dog.parts.imu = true; go(3); ok('sensor comes back by itself', (await web('/state')).imu);
await cmd('motors on'); await cmd('stand'); go(1); dog.parts.pca = false; go(.6); ok('motor board unplugged: motors off', /Servo driver stopped answering/.test(dog.log)); dog.parts.pca = true; go(3); ok('motor board comes back', (await web('/state')).pca);
s = await web('/state'); ok('wall power: battery check switched itself off', s.bst === 'none', s.bst);
dog.scene('dec11'); go(.5); w = await sweep(); ok('11 Dec program: Full sweep does nothing (as on the real dog)', w[0] > -3 && w[1] < 3, w);
await cmd('sit'); go(6); ok('11 Dec program: phone gone, motors stay on (the second bug)', dog.pulse(1) > 0); ok('11 Dec dog: front left never moves', Math.abs(dog.motor[0].deg) < 1);
dog.scene('blank'); await cmd('motors on'); await cmd('stand'); go(1.5); ok('blank memory: legs go to the wrong place', Math.abs(deg()[3]) > 40, deg());
await web('/calset?ch=3&center=2120&dir=-1'); go(.5); ok('calibrating fixes that leg', Math.abs(deg()[3]) < 2, deg()); await web('/cal?save=1'); dog.restart(); await cmd('motors on'); await cmd('stand'); go(1.5); ok('saved calibration survives a restart', Math.abs(deg()[3]) < 2, deg());
const table = {};
for (const c of [90, 50]) { dog.scene('battery'); dog.charge = c; go(1); s = await web('/state'); const o = table[c] = [];
  await cmd('motors on'); await cmd('stand'); go(1.5); o.push(dog.battA); await cmd('walk'); go(1.5); let a = 0, n = 0, lowSeen = false, v = 9; for (let i = 0; i < 400; i++) { dog.step(20); if (i % 40 === 0) web('/state').then(s => lowSeen ||= s.bst === 'low'); a += dog.battA; n++; v = Math.min(v, dog.volts); } o.push(a / n, v); console.log(`     ${c}%: stand ${o[0].toFixed(2)} A, walk ${o[1].toFixed(2)} A, lowest ${v.toFixed(2)} V, LOW while walking: ${lowSeen}`); }
ok('currents match FINAL-DESIGN.md (0.8 / 2.0 and 0.9 / 2.3 A) within 0.25', Math.abs(table[90][0] - .8) < .15 && Math.abs(table[90][1] - 2) < .25 && Math.abs(table[50][0] - .9) < .15 && Math.abs(table[50][1] - 2.3) < .3);
dog.scene('battery'); dog.charge = 90; go(1); await cmd('motors on'); await cmd('stand'); go(1.5); dog.motor.slice(0, 4).forEach(m => m.held = true); await cmd('lie'); let peak = 0; for (let i = 0; i < 100; i++) { dog.step(20); peak = Math.max(peak, dog.battA); } ok('four legs jammed, nearly full: about 4.8 A', Math.abs(peak - 4.8) < .4, peak.toFixed(2)); await alive(9); ok('power board overheats and the brain restarts', dog.restarts > 0);
dog.scene('battery'); dog.charge = 30; go(1); await cmd('motors on'); await cmd('stand'); go(1.5); dog.motor.slice(0, 4).forEach(m => m.held = true); await cmd('lie'); go(2); ok('jam on a part-empty battery: the program stops it', /Battery empty: all servo outputs off/.test(dog.log));
dog.scene('battery'); dog.charge = 8; go(4); await cmd('motors on'); s = await web('/state'); ok('low battery: refuses to move', !s.armed && /Battery (LOW|EMPTY)/.test(s.event), s.event);
let r = rest([0, 0, 0, 0]); ok('level when standing', Math.abs(r.pitch) + Math.abs(r.roll) < .5); r = rest([-60, -60, 0, 0]); ok('bow: nose down', r.pitch < -5, r.pitch.toFixed(1)); r = rest([90, 90, 90, 90]); ok('lying: level', Math.abs(r.pitch) + Math.abs(r.roll) < 2, r.pitch.toFixed(1));
console.log(bad ? `${bad} FAILED` : 'all passed'); process.exit(bad ? 1 : 0);
