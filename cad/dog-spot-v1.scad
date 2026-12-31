// Puppy spot V1 (2026-12-31): snap-in cap for the XIAO's USB hole in the side of Shell V5. Pull it off only to load code.
// Print in the ear colour, flat face down (as exported), no supports.
include <dog-puppy2-common.scad>
$fn=96; PRINT=true;
zc=46.6; R=26;                                   // hole centre height; R = where the outside face sits on the local z axis
st=(zc-(shell_top-shell_rt))/shell_rt; ct=sqrt(1-st*st);
a=atan2(st/shell_rt,ct/shell_rp);                // tilt of the cover's side at the hole
c=[37.2, shell[1]/2-shell_rp+shell_rp*ct-R*cos(a), zc-R*sin(a)];
module to_dog() translate(c) rotate([a-90,0,0]) children();
module to_print() rotate([90-a,0,0]) translate(-c) children();
module oval(w,h) offset(r=min(w,h)/2-0.01) square([w-min(w,h)+0.02,h-min(w,h)+0.02],center=true);
module spot() difference() {           // local: x along the dog, z outward, origin on the curve's axis
  union() {
    difference() { translate([0,0,R-1.2]) linear_extrude(2.8) oval(20,14); to_print() shell_solid(-0.1); }
    translate([0,0,R-2.6]) linear_extrude(3.6) square([12,7.4],center=true);
    for(s=[-1,1]) hull() { translate([s*5.4,0,R-5]) cube([1.2,6,0.01],center=true); translate([s*5.4,0,R-1]) cube([1.2,6,0.01],center=true); }
    for(s=[-1,1]) hull() { translate([s*6.1,0,R-3.2]) cube([1.3,6,0.2],center=true); translate([s*5.6,0,R-4.8]) cube([0.8,6,0.2],center=true); }
  }
  translate([0,0,R-5.1]) linear_extrude(4.1) square([9.6,20],center=true);
}
if(PRINT) rotate([180,0,0]) translate([0,0,-(R+1.6)]) spot(); else to_dog() spot();
