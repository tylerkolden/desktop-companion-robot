// Dog shell V4 (2026-12-31): Dog shell V3 for the battery-inside dog. Changes only:
//  - a USB-C charging hole in the chest, and a slot below it (open at the bottom, like the leg slots) for the ON/OFF switch
//  - cover screws match Deck V8: 2 on the left, 1 on the right
//  - paw-print air vents on both sides
// Dog shell V3 (Puppy V2 + tail servo): Dog shell V2 without the fixed tail. A fifth U-slot at
// the back, open at the bottom, slides over the tail servo's gear tower; the wagging tail
// (dog-tail-v1.scad) screws onto that servo from outside. The bottom of that slot is also a
// handy exit for the two 5V power wires. Everything else is the same as Dog shell V2.
// From V2: a slim round capsule, lowered straight down
// over the deck. It is narrower than the legs: the legs and their round thighs stay OUTSIDE,
// so they can swing 90 deg and the dog can lie flat. U-slots, open at the bottom, slide down
// over the four servo gear towers (the round thighs hide them).
// Held on by 4 M2 x 10 screws through the sides into the deck blocks.
// The head screws onto the flat top (2 M2 x 10 + nuts, put in BEFORE the shell goes on).
// Holes: USB-C on the left side, OLED wires and 2 chin screws on top.
// Print open side DOWN with tree supports (Bambu Studio: Support on, type tree(auto)).
include <dog-inside-power.scad>
$fn=56;
tail_pts=[[-73,0,44],[-80,0,52],[-83,0,60],[-81,0,67],[-77,0,70]];
blk_x=[-13,13]; blk_z=deck_z+deck_t+5;          // from dog-deck-v3.scad
usb=[13,9]; usb_x=37.2; usb_z=46.6;            // XIAO USB-C (deck V3 echo)
module gear_slot() for(sx=[-1,1]) hull() for(x=[shaft_x,shaft_x-gear_slot_back], z=[shaft_z,-10])
  translate([sx*x,0,z]) rotate([90,0,0]) cylinder(r=gear_slot_r,h=100,center=true);
tail_slot_r=9.5;   // was gear_slot_r (8.5): the case corners had only 0.3mm (pre-print check 2026-11-28)
module paw(s=1) scale(s) { translate([0,-1.6]) scale([1.25,1]) circle(d=5); for(a=[-54,-18,18,54]) translate([4.9*sin(a),-1.6+4.9*cos(a)]) circle(d=2.1); }
module shell() {
  difference() {
    shell_solid(0);
    shell_solid(wall);
    gear_slot();
    hull() for(z=[tail_shaft_z,tail_shaft_z-gear_slot_back,-10]) translate([-shell[0]/2-5,0,z]) rotate([0,90,0]) cylinder(r=tail_slot_r,h=20);   // tail servo: its case pokes through the wall, so the slot is wider
    for(x=blk_l) translate([x,50,blk_z]) rotate([90,0,0]) cylinder(d=m2_free,h=50);
    for(x=blk_r) translate([x,0,blk_z]) rotate([90,0,0]) cylinder(d=m2_free,h=50);
    translate([shell[0]/2-10,chg_cy,usb_z_dog]) rotate([0,90,0]) linear_extrude(20) offset(r=2.5) square([usb_open[1]-5,usb_open[0]-5],center=true);
    hull() for(z=[sw_z_dog,-10]) translate([shell[0]/2-10,0,z]) rotate([0,90,0]) cylinder(d=8.4,h=20);
    for(sy=[-1,1]) translate([-36,0,40.5]) mirror([0,sy<0?1:0,0]) rotate([90,0,180]) linear_extrude(50) paw(1.15);
    translate([usb_x-usb[0]/2,0,usb_z-usb[1]/2]) cube([usb[0],50,usb[1]]);
    translate([wire_hole[0][0],-wire_hole[1],shell_top-10]) cube([wire_hole[0][1]-wire_hole[0][0],2*wire_hole[1],20]);
    for(p=chin_screw) translate([p[0],p[1],shell_top-10]) cylinder(d=m2_free,h=20);
  }
}
shell();
assert(shell[1]/2+3<=leg_in_y,"Legs and thighs swing outside the body, 3mm+ gap (3.4 with Body V4)");
assert(case_top_y<=shell[1]/2-wall-1,"Servo case inside the shell wall");
assert(gear_slot_r-6>=2,"Slot clears the 12mm gear tower by 2mm+");
assert(shaft_z+gear_slot_r+3<=deck_z,"Wall above each slot");
assert(usb_z-usb[1]/2>=shaft_z+15+2,"USB hole above the front thigh");
assert(abs(wire_hole[1])+1<abs(chin_screw[0][1])-m2_free/2,"Wire hole clear of the chin screws");
assert(max(abs(chin_screw[0][1]),wire_hole[1])<=shell[1]/2-shell_rp,"Chin screws and wire hole on the flat top");
assert(tail_shaft_z+gear_slot_r+3<=shell_top-shell_rt+8,"Wall above the tail slot");
assert(tail_shaft_z+sqrt(pow(tail_slot_r,2)-pow(6.1+clr,2))>=tail_zc+11.25+1,"Tail slot clears the servo case corners by 1mm+");
assert(tail_gear_x<-shell[0]/2-0.5,"Tail gear tower pokes out past the shell, so the tail clears it");
echo(tail_slot_top=tail_shaft_z+gear_slot_r, slot_x=[shaft_x-gear_slot_back-gear_slot_r,shaft_x+gear_slot_r], slot_top=shaft_z+gear_slot_r);
