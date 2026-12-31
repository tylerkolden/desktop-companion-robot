// Shared numbers: battery and charger INSIDE the dog (2026-12-31). Used by Deck V8, Shell V4 and Switch bracket V1.
// Owner: "the battery is too low. make it higher and inside the dog". No belly tub any more.
// Whole-dog x/y; z = 0 at the deck's underside unless a name ends in _dog. Part sizes: maker drawings, not measured.
include <dog-puppy2-common.scad>
cell=[68.8,18.7]; hold=[77.05,20.65,14.95]; hold_side_h=9.6; hold_tab=[86.4,6.4]; cell_axis=9.3;   // LG MJ1 protected; Keystone 1042P
hold_c=[-19.5,-17.2]; hold_pad=2.2;                  // holder centre; pad lifts it over the deck screw heads
chg=[22.86,19.05,1.57]; chg_h=6.37; usb_out=1.12;    // Adafruit 4410
chg_x1=71.2; chg_cy=-4.6; chg_z=deck_t+4;            // board front edge, centre, underside
usb_open=[13,8]; usb_z_dog=deck_z+chg_z+3.2;
boost=[15.3,15.3,5.6]; bst=[50.2,8.2];               // Pololu U3V40F5 on edge: slot corner (x,y)
sw=[12.7,8.89+3.96,6.86]; sw_hole=6.6; sw_z_dog=15; sw_plate=[66,68.5];   // E-Switch toggle; bracket plate, x from/to
brk_w=26; brk_fl=[53,5.5]; brk_scr=[58.5,9.5];       // bracket: width, flange start x and thickness, screw x and +/-y
blk_l=[-50,13]; blk_r=[37];                          // cover screws: left side x, right side x (the cell is on the right)
