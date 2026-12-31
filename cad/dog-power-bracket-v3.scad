// Dog power bracket V3 (2026-12-31): hangs under the front of Deck V9 and holds the USB-C charger and a small slide switch,
// both facing DOWN, hidden behind the chest. V3: slide switch instead of the metal toggle; prints right way up.
// Charger slides in from above (parts forward) and the deck caps it. Switch (wires already on) slides in from the front,
// over the small lip; the shelf, roof ledges and end walls hold it. 2 M2 x 6 down through the deck into M2 x 4 inserts.
// Print: as exported (ports down), no supports.
include <dog-inside-power.scad>
$fn=48; PRINT=true;
bx=[60.6,62]; ch=chg[1]/2+0.5; z0=chg_z0-1.6; fx=69.5;           // fx: front of the switch pocket
hy=sw[0]/2+0.5; top=sw_z+sw[2]+0.9;                              // pocket half length, roof ledge height
module bracket() difference() {
  union() {
    translate([brk_fl[0],-brk_w/2,deck_z-brk_fl[1]]) cube([bx[1]-brk_fl[0],brk_w,brk_fl[1]]);
    hull() { translate([bx[0]-7.6,-brk_w/2,deck_z-brk_fl[1]]) cube([7.7,brk_w,0.1]); translate([bx[0],-brk_w/2,deck_z-brk_fl[1]-7.6]) cube([0.1,brk_w,0.1]); }   // 45 deg, so the flange prints
    translate([bx[0],chg_cy-ch-1.6,z0]) cube([bx[1]-bx[0],sw_c[1]+hy+1.5-(chg_cy-ch-1.6),deck_z-z0]);       // back wall
    for(m=[0,1]) translate([0,chg_cy,0]) mirror([0,m,0]) translate([bx[0],ch-1.6,z0]) cube([66.6-bx[0],3.2,deck_z-z0]);   // charger rails
    translate([bx[0],sw_c[1]-hy-1.5,z0]) cube([fx-bx[0],2*hy+3,deck_z-z0]);                                 // switch block
    translate([fx-0.1,sw_c[1]-5.8,z0]) cube([0.8,11.6,sw_z-z0+0.5]);                                        // lip
  }
  translate([chg_x-0.3,chg_cy-ch,chg_z0]) cube([chg[2]+0.6,2*ch,40]);                                        // charger board
  translate([bx[1],chg_cy-ch+1.6,z0-1]) cube([10,2*ch-3.2,60]);
  translate([bx[1],chg_cy-ch,chg_z0+5]) cube([10,5,40]);                                                     // outer rail open above here: the charger's solder holes are on this edge
  translate([bx[1],sw_c[1]-hy,sw_z]) cube([fx-bx[1]+0.01,2*hy,top-sw_z]);                                    // switch body
  translate([bx[1],sw_c[1]-5.7,sw_z]) cube([20,11.4,40]);                                                    // pins and wires
  translate([sw_c[0]-sw_sl[0]/2-0.5,sw_c[1]-3.7,z0-1]) cube([20,7.4,20]);                                    // slider slot
  for(sy=[-1,1]) translate([brk_scr[0],sy*brk_scr[1],deck_z-5]) cylinder(d=3.4,h=6);
  translate([51,-3.5,deck_z-14]) cube([6,7,20]);
}
if(PRINT) translate([-60,0,-z0]) bracket(); else bracket();
assert(chg_z0+chg[0]<=deck_z-0.3,"Charger board under the deck");
assert(abs(sw_z-sw_plate_t-z0)<0.01,"Shelf and charger rails end level, so it prints flat");
assert(sw_z-sw_sl[1]>=1.5,"Slider stays above the floor when the dog lies flat");
assert(7.4>=sw_sl[0]+sw_sl[2]+0.8,"Slider can travel");
