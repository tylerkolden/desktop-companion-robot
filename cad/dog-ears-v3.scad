// Dog ears V3 (Puppy V2, 2026-12-08), for Head V4. Print one LEFT and one RIGHT (mirror images: the hub is on the inside of each).
// Print flat, outer face down (the big round face on the bed), hub up, no supports.
// Why V3: with V2 the head curves away from the flat ear, so ear + gap + head wall + gap to the chin
// post was about 8.6mm, so an M2 x 10 caught only about 1.4mm of the 4mm insert (STL check 2026-12-08).
// V3 has a round HUB on the inside that reaches through a 9mm hole in the head wall and sits right on
// the chin post (its end is shaped to the post's slanted face). The M2 x 10 goes down a 5mm
// counterbore, so its head sits deep inside the hub: 3mm of hub floor, then all 4mm of the M2 x 4
// insert, and the tip stays 2mm off the bottom of the hole.
// The hubs also lock the head on (they pass through its wall), like V2's screws did.
include <dog-puppy2-common.scad>
part="left"; // [left,right]
$fn=48;
ear_t=3;
ear_out_y=31.1;                 // outer face, whole-dog y (V2: 31). Inner face 28.1 clears the head side (28.0)
hub_d=8; hub_gap=0.15;          // the hub end follows the chin post's (slanted, curved) face, 0.15 away
cb_d=5; seat_y=24.5;            // counterbore for the screw head; screw head seat (whole-dog y)
screw=10;
post_axis_y=21.45;              // chin post face on the screw axis (x=42, z=99), from the Head V4 chin STL
cb_h=ear_out_y-seat_y;
// The ear is placed on the dog with translate([ear_x,ear_out_y,ear_z]) rotate([90,0,0]) rotate([0,0,-10]).
// The hub is drawn in whole-dog coordinates, cut by the chin post, then turned back into ear coordinates.
module hub_world() difference() {
  translate([ear_x,0,ear_z]) rotate([-90,0,0]) translate([0,0,post_axis_y-3]) cylinder(d=hub_d,h=ear_out_y-ear_t-post_axis_y+3+0.5);
  translate([0,hub_gap,0]) import("stl/dog-head-v4-chin.stl");
}
module ear() difference() {
  union() {
    linear_extrude(ear_t) hull() { circle(d=14); translate([2,-16]) circle(d=27); }
    rotate([0,0,10]) rotate([-90,0,0]) translate([-ear_x,-ear_out_y,-ear_z]) hub_world();
  }
  translate([0,0,-1]) cylinder(d=m2_free,h=40);
  translate([0,0,-1]) cylinder(d=cb_d,h=cb_h+1);
}
if(part=="left") ear();
else if(part=="right") mirror([1,0,0]) ear();   // mirror image of the left ear
else assert(false,"part must be left or right");
tip_y=seat_y-screw;
assert(tip_y<=post_axis_y-4+0.01,"Screw reaches through the whole M2 x 4 insert");
assert(tip_y>=12.5+0.5,"Screw tip stays off the bottom of the post hole (hole ends at y=12.5)");
assert(seat_y-post_axis_y>=2.5,"Hub floor under the screw head is 2.5mm+ (on the axis)");
assert((hub_d-cb_d)/2>=1.2,"Hub wall around the counterbore 1.2mm+");
assert(ear_out_y-ear_t>=27.97+0.1,"Ear clears the side of the head (head is 27.97 at its widest, from the STL)");
echo(cb_h=cb_h,tip_y=tip_y);
