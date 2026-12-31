"""Draws the whole-dog schematics in docs/wiring/images (SVG). Needs only Python.

    python scripts/build_schematics.py            writes the four SVG files
The PNG copies are made from them by scripts/build_package.py. This does not touch the book.
The connections are the ones in docs/POWER-INSIDE-18650.md; change both together.
"""
from html import escape
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / 'docs/wiring/images'
RED, BLK, BLU, GRN, ORG = '#d6202a', '#1c1c1c', '#1d6fd1', '#1c9a4b', '#d17a00'
BG = '#fffdf7'


class Drawing:
    def __init__(self, w, h, title, sub):
        self.w, self.h, self.out = w, h, []
        self.text(w / 2, 46, title, 30, 'middle', bold=True)
        self.text(w / 2, 76, sub, 17, 'middle', '#5a5048')

    def text(self, x, y, s, size=17, anchor='start', fill='#221c18', bold=False):
        for i, line in enumerate(s.split('\n')):
            self.out.append(f'<text x="{x}" y="{y + i * size * 1.3:.0f}" font-size="{size}" text-anchor="{anchor}" fill="{fill}"'
                            f'{" font-weight=\"700\"" if bold else ""}>{escape(line)}</text>')

    def box(self, x, y, w, h, fill, title='', sub='', ink='#fff', ty=30):
        self.out.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="12" fill="{fill}"/>')
        if title: self.text(x + w / 2, y + ty, title, 19, 'middle', ink, True)
        if sub: self.text(x + w / 2, y + ty + 23, sub, 15, 'middle', ink)

    def wire(self, pts, colour, width=5):
        d = 'M' + 'L'.join(f'{x} {y}' for x, y in pts)   # the pale edge makes a crossing look like a bridge, not a join
        self.out.append(f'<path d="{d}" fill="none" stroke="{BG}" stroke-width="{width + 9}"/><path d="{d}" fill="none" stroke="{colour}" stroke-width="{width}" stroke-linejoin="round"/>')

    def dot(self, x, y, colour): self.out.append(f'<circle cx="{x}" cy="{y}" r="8" fill="{colour}"/>')

    def pin(self, x, y, s, side='l', fill='#fff'):       # label inside a box, beside its edge
        self.text(x + (10 if side == 'l' else -10), y + 6, s, 16, 'start' if side == 'l' else 'end', fill, True)

    def resistor(self, x, y): self.out.append(f'<rect x="{x - 13}" y="{y}" width="26" height="62" rx="6" fill="#e9d2a6" stroke="#6b5232" stroke-width="3"/>')

    def cap(self, x, y, colour):
        self.out.append(f'<rect x="{x - 24}" y="{y}" width="48" height="16" fill="{BG}"/><path d="M{x - 24} {y}h48M{x - 24} {y + 16}h48" stroke="{colour}" stroke-width="6"/>')

    def key(self, x, y, rows):
        self.text(x, y, 'Wire key', 20, bold=True)
        for i, (c, s) in enumerate(rows):
            self.out.append(f'<path d="M{x} {y + 28 + i * 30}h64" stroke="{c}" stroke-width="6"/>'); self.text(x + 80, y + 34 + i * 30, s)

    def rules(self, x, y, rows, title='Rules'):
        self.text(x, y, title, 20, bold=True)
        for i, s in enumerate(rows): self.text(x, y + 34 + i * 30, s)

    def save(self, name):
        (OUT / name).write_text(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {self.w} {self.h}" font-family="Arial,Helvetica,sans-serif">'
                                f'<rect width="{self.w}" height="{self.h}" fill="{BG}"/>{"".join(self.out)}</svg>\n', encoding='utf-8')


def battery():
    d = Drawing(1600, 940, 'Drawing 1: battery power', 'A map of connections, not of where pins sit. Read the printed labels on YOUR boards. Designed, not built yet.')
    GND = 620
    d.wire([(260, 185), (900, 185)], RED, 7); d.wire([(260, 250), (300, 250), (300, GND), (1270, GND)], BLK, 7)
    d.wire([(480, 185), (480, 330)], RED, 7); d.wire([(480, 470), (480, GND)], BLK, 7)
    d.wire([(740, 185), (740, 400)], RED); d.wire([(740, 416), (740, GND)], BLK); d.cap(740, 400, BLK)
    d.wire([(830, 185), (830, GND)], ORG, 4); d.resistor(830, 290); d.resistor(830, 500)
    d.wire([(1020, 300), (1020, GND)], BLK, 7)
    d.wire([(1140, 185), (1270, 185)], RED, 7); d.wire([(1270, 245), (1215, 245), (1215, GND)], BLK, 7)
    d.wire([(830, 430), (1090, 430), (1090, 530), (1270, 530)], ORG, 4)
    d.wire([(1150, 530), (1150, 566)], ORG, 4); d.wire([(1150, 582), (1150, GND)], BLK, 4); d.cap(1150, 566, BLK)
    d.wire([(1480, 390), (1480, 490)], RED, 4)
    d.out.append('<path d="M1462 424h36l-18 26z" fill="#1c1c1c"/><path d="M1462 453h36" stroke="#1c1c1c" stroke-width="5"/>')
    for x, c in ((480, RED), (740, RED), (830, RED)): d.dot(x, 185, c)
    for x in (480, 740, 830, 1020, 1150, 1215): d.dot(x, GND, BLK)
    d.dot(830, 430, ORG); d.dot(1150, 530, ORG)
    d.box(40, 135, 220, 150, '#2c3a78', 'BATTERY', 'LG MJ1 18650\n3.0 to 4.2 V\nin a 1042P holder', ty=34); d.pin(260, 185, '+', 'r'); d.pin(260, 250, '-', 'r')
    d.box(325, 160, 105, 50, '#c4421f', '5 A FUSE', ty=32); d.text(377, 235, 'close to the holder', 15, 'middle')
    d.box(545, 145, 150, 80, '#4d4d4d', 'SWITCH', ty=28); d.pin(545, 190, 'middle'); d.pin(695, 190, 'pin 1', 'r'); d.text(620, 250, 'pin 3: covered', 15, 'middle')
    d.box(380, 330, 210, 140, '#1f5fbf', 'CHARGER', 'Adafruit 4410\nUSB-C, faces down', ty=62); d.text(480, 352, 'BAT', 16, 'middle', '#fff', True); d.text(480, 460, 'GND', 16, 'middle', '#fff', True)
    d.box(900, 145, 240, 155, '#6e2b86', '5 V POWER BOARD', 'Pololu 4012\nEN: leave empty', ty=80); d.pin(900, 185, 'VIN'); d.pin(1140, 185, 'VOUT', 'r'); d.text(1020, 290, 'GND', 16, 'middle', '#fff', True)
    d.box(1270, 130, 290, 260, '#1e6b3b', 'MOTOR BOARD', 'PCA9685', ty=160); d.pin(1270, 185, 'V+  green block'); d.pin(1270, 245, 'GND  green block'); d.text(1480, 378, 'header V+', 16, 'middle', '#fff', True)
    d.box(1270, 490, 290, 160, '#333', 'BRAIN', 'XIAO ESP32C3', ty=90); d.pin(1270, 530, 'D1'); d.pin(1270, GND, 'GND'); d.text(1480, 512, '5V', 16, 'middle', '#fff', True)
    d.text(726, 460, '47 uF\nstriped leg\nto GND', 15, 'end'); d.text(852, 318, '100k'); d.text(852, 528, '100k'); d.text(845, 456, 'sense point:\nhalf the battery volts', 15)
    d.text(1118, 582, '0.1 uF', 15, 'end'); d.text(1455, 436, '1N5819, stripe\ntoward the brain', 15, 'end'); d.text(610, GND + 30, 'ground: every black wire joins', 16)
    d.key(40, 735, [(RED, 'plus: thick is 22 AWG battery or 5 V power'), (BLK, 'ground (GND)'), (ORG, 'battery sense, thin')])
    d.text(40, 880, 'A dot is a join. A wire with a gap around it only crosses.', 16)
    d.rules(720, 735, ['1. Solder with no battery in the holder. An adult does this.', '2. Switch OFF before you plug in the code cable or the charger.', '3. Never connect the wall supply and this power board together.',
                       '4. The wire from battery to charger is live even with the switch off.', "5. The brain's ground really runs through the red block (drawing 2)."])
    d.save('dog-1-battery-power.svg')


def signals():
    d = Drawing(1600, 900, 'Drawing 2: messages and motors', 'The same on wall power and on battery. Left and right are the DOG\'s, seen from behind it.')
    rows = [('3V3', RED), ('GND', BLK), ('SDA', BLU), ('SCL', GRN)]; bus = [710, 740, 770, 800]; tops = [150, 372, 560]
    for i, (n, c) in enumerate(rows):
        y = 240 + i * 45; d.wire([(300, y), (bus[i], y)], c)
    for i, (n, c) in enumerate(rows):
        ys = [t + 28 + i * 28 for t in tops]; d.wire([(bus[i], ys[0]), (bus[i], ys[2])], c)
    for i, (n, c) in enumerate(rows):
        for t in tops: d.wire([(bus[i], t + 28 + i * 28), (900, t + 28 + i * 28)], c); d.dot(bus[i], t + 28 + i * 28, c)
        d.dot(bus[i], 240 + i * 45, c)
    d.box(60, 150, 240, 300, '#333', 'BRAIN', 'XIAO ESP32C3', ty=34)
    for i, s in enumerate(['3V3', 'GND', 'D4 = SDA', 'D5 = SCL']): d.pin(300, 240 + i * 45, s, 'r')
    d.box(410, 150, 210, 300, '#bf3427', 'RED BLOCK', '5 holes in a row are one', ty=34)
    for i, (n, c) in enumerate(rows): d.out.append(f'<rect x="425" y="{224 + i * 45}" width="180" height="32" rx="6" fill="#fff"/>'); d.text(515, 246 + i * 45, n + ' row', 16, 'middle', c, True)
    for t, name, sub, col in ((150, 'SCREEN', 'SSD1306, 0x3C', '#111'), (372, 'MOTION SENSOR', 'MPU6050, 0x68', '#1e4f66'), (560, 'MOTOR BOARD', 'PCA9685, 0x40', '#1e6b3b')):
        d.box(900, t, 270, 140 if t < 500 else 240, col); q = 1130 if t > 500 else 1160; d.text(q, t + 58, name, 18, 'end', '#fff', True); d.text(q, t + 82, sub, 15, 'end', '#fff')
        for i, s in enumerate(['VCC', 'GND', 'SDA', 'SCL']): d.pin(900, t + 28 + i * 28, s)
    d.text(910, 780, 'OE: leave as it is', 14, fill='#fff')
    for i, s in enumerate(['front left leg', 'front right leg', 'back left leg', 'back right leg', 'tail']):
        y, m = 588 + i * 46, 170 + i * 124; x = 1210 + i * 18; d.wire([(1170, y), (x, y), (x, m + 46), (1330, m + 46)], '#7d7468', 4); d.text(1160, y + 6, str(i), 16, 'end', '#fff', True)
        d.box(1330, m, 220, 92, '#2f5fd0', f'MOTOR {i}', s, ty=40)
    d.key(60, 510, [(RED, '3.3 V, for the boards (never the motors)'), (BLK, 'ground (GND)'), (BLU, 'SDA: the messages'), (GRN, 'SCL: the beat'), ('#7d7468', 'motor cable, three wires')])
    d.rules(60, 740, ['Motor plug: brown or black = GND, red = V+, orange or yellow = signal.', 'All boards share the same two message wires. Each answers only to its own number (0x3C, 0x68, 0x40).',
                      'Pin order differs between boards. Match the printed words, not the position.'], 'Remember')
    d.save('dog-2-messages-motors.svg')


def wall():
    d = Drawing(1600, 700, 'Drawing 3: wall power, as the dog is today', 'Use this until the battery parts go in. The four wires between the boards are in drawing 2.')
    d.wire([(350, 200), (640, 200)], RED, 7); d.wire([(350, 260), (640, 260)], BLK, 7); d.wire([(350, 460), (640, 460)], '#7d7468', 7)
    d.wire([(780, 400), (780, 330)], '#1d6fd1', 5)
    d.box(60, 140, 290, 180, '#5b4636', '5 V WALL SUPPLY', 'for the motors', ty=34); d.pin(350, 200, '+', 'r'); d.pin(350, 260, '-', 'r')
    d.box(640, 140, 300, 190, '#1e6b3b', 'MOTOR BOARD (PCA9685)', ty=34); d.pin(640, 200, 'V+  green block'); d.pin(640, 260, 'GND  green block')
    d.box(60, 400, 290, 120, '#5b4636', 'COMPUTER', 'USB data cable', ty=50); d.box(640, 400, 300, 120, '#333', 'BRAIN', 'XIAO ESP32C3', ty=50)
    d.text(796, 372, '4 wires, drawing 2', 16)
    d.rules(1010, 180, ['1. Unplug the wall supply before you upload', '\u00a0\u00a0\u00a0\u00a0or open the monitor.', '2. The brain gets power from USB.', '\u00a0\u00a0\u00a0\u00a0Its 5V pin stays empty.', '3. 5 V goes to the green block only,', '\u00a0\u00a0\u00a0\u00a0never to VCC or 3V3.', '4. The two grounds meet at the motor board.'])
    d.rules(60, 590, ['Turn the supply off, then disconnect it for good, before the battery wiring goes in.'], 'Moving to battery')
    d.save('dog-3-wall-power.svg')


def places():
    d = Drawing(1600, 860, 'Drawing 4: where everything sits', 'Seen from above, cover off. Sizes and places come from the computer model, not from a built dog.')
    S, X, Y = 9.2, 760, 440
    def b(x, y, w, h, fill, s='', size=17, ink='#fff', dash=False):
        px, py = X + x * S, Y - (y + h) * S
        d.out.append(f'<rect x="{px:.0f}" y="{py:.0f}" width="{w * S:.0f}" height="{h * S:.0f}" rx="7" fill="{fill}"{" stroke=\"#4a3a2c\" stroke-width=\"3\" stroke-dasharray=\"9 6\"" if dash else ""}/>')
        if s: d.text(px + w * S / 2, py + h * S / 2 + 6 - (s.count('\n') * size * .65), s, size, 'middle', ink, True)
    b(-76, -31, 146, 62, '#ead9b4'); b(-58, -27.5, 77, 20.6, '#2c3a78', 'BATTERY in its holder (plus end toward the head)')
    b(-46, -4.8, 62.5, 25.4, '#1e6b3b'); d.text(X - 15 * S, Y - 8.3 * S, 'MOTOR BOARD', 17, 'middle', '#fff', True)
    b(-40, -4.4, 45, 7.6, '#111', 'motor plugs'); b(-20, 12.5, 10.5, 8, '#35a45f', 'green\nblock', 15); b(-46, 4.5, 4, 15, '#111')
    b(28.3, 3, 17.8, 21, '#333', 'BRAIN\nXIAO', 17); b(24, -22.25, 22, 16.5, '#bf3427', 'RED\nBLOCK', 17)
    b(50.7, 8.7, 5.6, 15.3, '#6e2b86'); b(63.3, -19.4, 5, 19, '#8fb1e6', dash=True); b(62.6, 2.25, 6.6, 12.7, '#c9c9c9', dash=True)
    b(48, -24, 5, 26, '#c4421f')
    def note(x, y, tx, ty, s, anchor='middle'):
        d.out.append(f'<path d="M{X + x * S:.0f} {Y - y * S:.0f}L{tx} {ty}" stroke="#4a3a2c" stroke-width="2"/>'); d.text(tx + (8 if anchor == 'start' else 0), ty + (6 if anchor == 'start' else 22), s, 17, anchor)
    note(-44, 19, 300, 118, ''); d.text(300, 110, 'header: 4 wires to the red block, and V+ to the diode', 17, 'middle')
    note(53.5, 23, 1240, 118, ''); d.text(1240, 110, '5 V power board, on its edge. 47 uF lies in front', 17, 'middle')
    note(68, 9, 1435, 330, 'SWITCH\nunder the plate,\nslider down', 'start'); note(67, -10, 1435, 520, 'CHARGER\nunder the plate,\nport down', 'start')
    note(50.5, -23, 1225, 738, 'fuse, with the resistors and 0.1 uF above it')
    d.text(85, Y + 6, 'TAIL', 22, bold=True); d.text(1510, 446, 'HEAD', 22, bold=True)
    d.rules(60, 780, ['All five motor cables come up on the left side, through three slots. The motors and the motion sensor sit below, in the body. Dashed parts are under the plate.'], 'Left side of the dog is at the top of this picture')
    d.save('dog-4-where-things-go.svg')


if __name__ == '__main__':
    battery(); signals(); wall(); places(); print('wrote 4 schematics to', OUT)
