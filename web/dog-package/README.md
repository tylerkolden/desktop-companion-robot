# Source of the robot dog package

`python scripts/build_package.py` turns this into `robot-dog-package/`.

| Here | What |
|---|---|
| `emulator/` | Stand-in Arduino parts and a wrapper around the real `Dog.ino` and `Web.ino` |
| `emulator/built/new.wasm` | This repository's Dog program |
| `emulator/built/old.wasm` | The program that was on the dog on 11 December 2026 (commit 1c5d12a) |
| `page/robot.js` | The simulator: motors, balance, sensor, battery. No page code |
| `page/play.js` | The Play page |
| `page/test.mjs` | Checks for both |

After you change the Dog program:

```bash
python -m pip install ziglang numpy trimesh markdown
PYTHON=python bash web/dog-package/emulator/build.sh web/dog-package/emulator/built/new.wasm
node web/dog-package/page/test.mjs web/dog-package/emulator/built/new.wasm web/dog-package/emulator/built/old.wasm
python scripts/build_package.py
```

The motor, battery and heat numbers are at the top of `robot.js`. They are typical values, not measurements. Replace them when the real dog has been measured.
