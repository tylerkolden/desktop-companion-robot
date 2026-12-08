// Dog power tray V2 (2026-12-08): carries the 5V 5A UBEC inside the bay of Battery tub V4.
// Its own part so it can be reprinted in ~15 minutes if the UBEC arrives a different size:
// only the ubec=[...] numbers in dog-power2-common.scad change.
//  - UBEC pocket along the dog on the right (+y) side: two flexing side walls with lips snap over the
//    UBEC's heat-shrink sleeve; low end stops at both ends let the wires out.
//  - A window under the UBEC lets air reach the vents in the tub floor.
//  - An ear block at the front (+y, beside the toggle) drops over the tub's 2 insert posts:
//    2 M2 x 5 screws down into M2 x 4 inserts.
//  - A tongue at the back slides into the slot at the bottom of the tub's middle wall (tongue first, then lower the front).
// Print floor down (as exported), no supports. Units mm, same frame as dog-battery-tub-v4.scad.
include <dog-power2-common.scad>
$fn=40;
fl=1.2;                    // tray floor
lip=1.0; lip_t=1.0;        // lips hook 0.25 over the UBEC after the wiggle room
z0=base_t;
u_top=z0+fl+ubec[2]+0.2;   // underside of the lips
eb_x=[posts[0][0]-5, min(posts[0][0]+5, bay_x[1]-gap)];
eb_y=[sw_y+sw_body[1]/2+0.3, in_w/2-gap]; eb_top=post_top+1.8;
tray_x0=bay_x[0]+gap;
module tray() difference() {
  union() {
    translate([tray_x0,ub_y0-twt,z0]) cube([eb_x[1]-tray_x0,ub_y1-ub_y0+2*twt,fl]);           // floor
    for(s=[0,1]) {                                                                            // snap walls (long sides)
      translate([ub_x0+2, s==0 ? ub_y0-twt : ub_y1, z0]) cube([ub_x1-ub_x0-4,twt,u_top-z0+lip_t]);
      translate([ub_x0+2, s==0 ? ub_y0 : ub_y1-lip, u_top]) hull() {
        translate([0, s==0 ? -0.01 : 0, 0]) cube([ub_x1-ub_x0-4,lip+0.01,0.2]);
        translate([0, s==0 ? -0.01 : lip, lip_t-0.01]) cube([ub_x1-ub_x0-4,0.01,0.01]);
      }
    }
    for(x=[ub_x0-twt, ub_x1]) translate([x,ub_y0-twt,z0]) cube([twt,ub_y1-ub_y0+2*twt,fl+3]);   // low end stops
    translate([eb_x[0],eb_y[0],z0]) cube([eb_x[1]-eb_x[0],eb_y[1]-eb_y[0],eb_top-z0]);          // ear block
    translate([tray_x0-1.2+0.3,(ub_y0+ub_y1)/2-hook_slot[0]/2+1,z0]) cube([1.2-0.3+0.01,hook_slot[0]-2,fl]);  // rear tongue
  }
  for(p=posts) translate([p[0],p[1],z0-1]) {
    cylinder(d=post_d+2*0.5,h=post_top-z0+1);                    // pocket over each post (0.5 per side)
    cylinder(d=m2_free,h=eb_top-z0+2);                          // M2 screw hole
  }
  translate([ub_x0+4,ub_y0+3,z0-1]) cube([ub_x1-ub_x0-8,ub_y1-ub_y0-6,fl+2]);   // air window
}
intersection() {
  tray();
  union() {
    translate([(bay_x[0]+bay_x[1])/2,0,0]) hull() for(sx=[-1,1],sy=[-1,1])
      translate([sx*((bay_x[1]-bay_x[0])/2-2.5),sy*(in_w/2-2.5),0]) cylinder(r=2.5-gap,h=tub_h);
    translate([bay_x[0]-2,(ub_y0+ub_y1)/2-hook_slot[0]/2,0]) cube([2+gap+0.01,hook_slot[0],tub_h]);   // tongue only
  }
}
// --- checks ---
assert(ub_x1+twt<=eb_x[0]+0.01,"Ear block in front of the UBEC pocket");
assert(eb_y[0]>=sw_y+sw_body[1]/2+0.2,"Ear block clear of the toggle body");
for(p=posts) assert(p[1]-post_d/2-0.5>=eb_y[0]-0.01 && p[1]+post_d/2+0.5<=eb_y[1]+0.01 && p[0]-post_d/2-0.5>=eb_x[0] && p[0]+post_d/2+0.5<=eb_x[1]+0.01,"Posts inside the ear block");
assert(eb_top-post_top>=1.6,"1.6mm+ of ear on top of each post");
assert(u_top+lip_t<=tub_h-1.5,"Snap walls 1.5mm+ below the body floor");
assert(ub_y1+twt<=in_w/2-gap+0.01,"UBEC wall clear of the tub wall");
echo(ubec_pocket=[ub_x0,ub_x1,ub_y0,ub_y1], ubec_max=[ub_x1-ub_x0-2*c, ub_y1-ub_y0-2*c, u_top-z0-fl-0.2], ear_block=[eb_x,eb_y,eb_top]);
