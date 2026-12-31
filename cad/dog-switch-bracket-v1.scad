// Dog switch bracket V1 (2026-12-31): hangs under the front of Deck V8 and holds the ON/OFF toggle at the chest.
// 2 M2 x 6 down through the deck into M2 x 4 inserts in the flange. The switch goes in from behind, nut in front.
// Print: front face down (as exported), no supports.
include <dog-inside-power.scad>
$fn=48; PRINT=true; PARTS=false;
module bracket() difference() {
  union() {
    translate([brk_fl[0],-brk_w/2,deck_z-brk_fl[1]]) cube([sw_plate[1]-brk_fl[0],brk_w,brk_fl[1]]);
    translate([sw_plate[0],-9.5,sw_z_dog-8]) cube([sw_plate[1]-sw_plate[0],19,deck_z-sw_z_dog+8]);
    for(y=[-9.5,7.5]) hull() { translate([sw_plate[0],y,sw_z_dog-3]) cube([1,2,deck_z-sw_z_dog+3]); translate([sw_plate[0]-11,y,deck_z-1]) cube([12,2,1]); }
  }
  translate([sw_plate[0]-1,0,sw_z_dog]) rotate([0,90,0]) cylinder(d=sw_hole,h=10);
  for(sy=[-1,1]) translate([brk_scr[0],sy*brk_scr[1],deck_z-5]) cylinder(d=3.4,h=6);
  translate([51,-3.5,deck_z-10]) cube([6,7,20]);
}
if(PRINT) rotate([0,90,0]) translate([-sw_plate[1],0,0]) bracket(); else bracket();
assert(sw_plate[0]-sw[1]>=shaft_x+5.9+1,"Switch body in front of the front servos");
