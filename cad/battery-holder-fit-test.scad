// Fit test for the Keystone 1042P: the battery corner of Deck V9, cut out on its own. Print it before the full plate.
// Keystone PCN 26-026 (28 Sep 2026) changed the 1042P base to Rev C; Deck V9 was drawn from the older drawing.
use <dog-deck-v9.scad>
intersection() { deck(); translate([-70,-40,-1]) cube([96,33.8,40]); }
