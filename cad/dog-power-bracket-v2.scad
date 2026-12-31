// Dog power bracket V2 (2026-12-31): hangs under the front of Deck V9 and holds the USB-C charger and the ON/OFF switch,
// both facing DOWN, hidden behind the chest. Charger slides in from above (parts forward) and the deck caps it.
// Switch drops in from above, nut from below. 2 M2 x 6 down through the deck into M2 x 4 inserts.
// Print: upside down (as exported), no supports.
include <dog-inside-power.scad>
$fn=48; PRINT=true;
bx=[60.6,62]; ch=chg[1]/2+0.5; z0=chg_z0-1.6; sx=[62.4,70];
module bracket() difference() {
  union() {
    translate([brk_fl[0],-brk_w/2,deck_z-brk_fl[1]]) cube([bx[1]-brk_fl[0],brk_w,brk_fl[1]]);
    translate([bx[0],chg_cy-ch-1.6,z0]) cube([bx[1]-bx[0],2*ch+3.2,deck_z-z0]);                         // behind the charger
    for(m=[0,1]) translate([0,chg_cy,0]) mirror([0,m,0]) translate([bx[0],ch-1.6,z0]) cube([66.6-bx[0],3.2,deck_z-z0]);   // rails
    translate([bx[0],sw_c[1]-8.6,sw_z-sw_plate_t]) cube([sx[1]-bx[0],17.2,sw_plate_t]);                  // switch shelf
    translate([bx[0],sw_c[1]-8.6,sw_z-sw_plate_t]) cube([bx[1]-bx[0],17.2,deck_z-sw_z+sw_plate_t]);
    for(y=[-8.6,7]) translate([bx[0],sw_c[1]+y,sw_z-sw_plate_t]) cube([sx[1]-bx[0],1.6,deck_z-sw_z+sw_plate_t]);
  }
  translate([chg_x-0.3,chg_cy-ch,chg_z0]) cube([chg[2]+0.6,2*ch,40]);                                     // the board
  translate([bx[1],chg_cy-ch+1.6,z0-1]) cube([10,2*ch-3.2,60]);
  translate([sw_c[0],sw_c[1],0]) cylinder(d=sw_hole,h=40);
  for(sy=[-1,1]) translate([brk_scr[0],sy*brk_scr[1],deck_z-5]) cylinder(d=3.4,h=6);
  translate([51,-3.5,deck_z-10]) cube([6,7,20]);
}
if(PRINT) rotate([180,0,0]) translate([0,0,-deck_z]) bracket(); else bracket();
assert(chg_z0+chg[0]<=deck_z-0.3,"Charger board under the deck");
assert(sw_z-8.89-sw_lever>=1,"Switch lever stays above the floor when the dog lies flat");
assert(sw_c[0]-sw[2]/2>=bx[1]+0.5,"Switch body in front of the back wall");
