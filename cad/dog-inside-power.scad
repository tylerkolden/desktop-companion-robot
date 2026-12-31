// Shared numbers: battery and charger INSIDE the dog (2026-12-31). Used by Deck V9, Shell V5, Power bracket V3 and the side spot.
// Owner: "the battery is too low. make it higher and inside the dog". No belly tub any more.
// Whole-dog x/y; z = 0 at the deck's underside unless a name ends in _dog. Part sizes: maker drawings, not measured.
include <dog-puppy2-common.scad>
cell=[68.8,18.7]; hold=[77.05,20.65,14.95]; hold_side_h=9.6; hold_tab=[86.4,6.4]; cell_axis=9.3;   // LG MJ1 protected; Keystone 1042P
hold_c=[-19.5,-17.2]; hold_pad=2.2;                  // holder centre; pad lifts it over the deck screw heads
chg=[22.86,19.05,1.57]; chg_h=6.37; usb_out=1.12;    // Adafruit 4410
// Owner: "i do not like all those ports and plugs. can we make it simpler, cleaner?" Charger and switch now face DOWN,
// hidden in the open gap between the body frame (x=60) and the cover (x=73) under the chest. No holes in the cover for them.
chg_x=63.3; chg_cy=-9.9; chg_z0=6.7;                 // board back face, centre, lower edge (whole-dog z); parts face forward
boost=[15.3,15.3,5.6]; bst=[50.2,8.2];               // Pololu U3V40F5 on edge: slot corner (x,y)
// C&K 1101M2S3CQE2 slide switch, 6 A (owner: "that switch is a bit much. anything a litte more elegant and fitting?"). C&K drawing:
sw=[12.70,6.60,6.35]; sw_sl=[3.86,5.08,2.41]; sw_pin=6.35;   // body (y,x,z); slider square, height, travel; pins
sw_c=[65.9,8.6]; sw_z=7.1; sw_plate_t=2.0;                    // centre; underside of the body; shelf. Slider points down
brk_w=26; brk_fl=[53,5.5]; brk_scr=[58.5,9.5];       // bracket: flange width, start x, thickness; screw x and +/-y
blk_l=[-50,13]; blk_r=[37];                          // cover screws: left side x, right side x (the cell is on the right)
