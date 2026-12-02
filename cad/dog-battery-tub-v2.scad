// Dog battery tub V2 (2026-12-02): V1 with more wiggle room: 1.25mm each end, 0.65 each side, 1mm on top.
// Dog battery tub V1 (Puppy V2, 2026-12-02): holds the owner's JLJLUP LP103665 LiPo (3.7V 3000mAh,
// about 65 x 36 x 10, measured on the grid sheet) UNDER the body floor, like a little belly.
// Low and in the middle = the dog is harder to tip over. The legs swing outside it (they sit 35mm+ out).
// Fit: battery in the tub, lead out of the notch at the front end, then 4 M2 x 5 screws up through the
// tabs into M2 x 3 inserts in the floor of Dog body V7. The lead goes up through the floor hole.
// Print open side UP (as exported), no supports. Units mm, whole-dog coordinates (z=0 = body underside).
include <dog-puppy2-common.scad>
$fn=48;
bat=[65,36,10];                 // battery, from the owner's grid photos (+/-1mm)
in=[bat[0]+2.5, bat[1]+1.3, bat[2]+1.0];   // pocket: a little extra for the puffy pouch edges
wall_t=1.6; base_t=1.6; r=6;    // rounded corners, cute belly
tab=[7,6,2.4]; tab_y=22.0; tab_x=20; tab_hole=2.9;      // tabs match tub_pts in dog-body-v7.scad
notch=[9,4];                    // lead notch at the front (+x) end, top edge
out=[in[0]+2*wall_t, in[1]+2*wall_t, in[2]+base_t];
module rbox(s,rr,h) hull() for(sx=[-1,1],sy=[-1,1]) translate([sx*(s[0]/2-rr),sy*(s[1]/2-rr),0]) cylinder(r=rr,h=h);
module tub() difference() {
  union() {
    hull() {                                            // body: rounded bottom edge
      translate([0,0,1.5]) rbox(out,r,out[2]-1.5);
      rbox([out[0]-3,out[1]-3],r-1.5,1.5);
    }
    for(sx=[-1,1],sy=[-1,1]) translate([sx*tab_x-tab[0]/2, sy>0 ? out[1]/2-1 : -out[1]/2-tab[1]+1, out[2]-tab[2]]) cube([tab[0],tab[1],tab[2]]);
  }
  translate([0,0,base_t]) rbox([in[0],in[1]],2.5,in[2]+1);     // V2: tighter inside corners so the square battery corners fit
  for(sx=[-1,1],sy=[-1,1]) translate([sx*tab_x,sy*tab_y,-1]) cylinder(d=tab_hole,h=out[2]+2);
  translate([out[0]/2-wall_t-1,-notch[0]/2,out[2]-notch[1]]) cube([wall_t+2,notch[0],notch[1]+1]);
}
tub();
// whole-dog position: translate([0,0,-out[2]]) tub();  (top face against the body floor)
assert(abs(tab_y)-tab_hole/2>=out[1]/2+0.25-0.001,"Tab holes outside the tub wall");
assert(tab_y+tab[1]/2<=body_inner_w/2+body_wall_t,"Tabs inside the body outline");
assert(out[1]/2+3<=leg_in_y,"Legs 3mm+ outside the tub");
echo(tub=out, tub_bottom_z=-out[2]);
