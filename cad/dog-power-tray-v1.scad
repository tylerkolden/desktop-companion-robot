// Dog power tray V1 (2026-12-08): a small printed tray that carries the USB-C charger (TP4056) and the
// 5V boost converter inside the front bay of Battery tub V3. It is its own part so it can be reprinted
// in ~15 minutes if a board arrives a different size: only the boost numbers below change.
//  - Charger pocket at the front, +y side: its USB-C socket lines up with the opening in the tub's front wall.
//    Two flexing side walls with lips snap over the board edges (same idea as the XIAO saddle on the deck).
//  - Boost pocket at the back, long side across the dog. Same snap walls. A window under it lets air
//    reach the vents in the tub floor.
//  - An ear block on the -y side drops over the tub's 2 insert posts: 2 M2 x 5 screws down into M2 x 4 inserts.
//  - A tongue at the back slides into the slot at the bottom of the tub's middle wall (put it in tongue first,
//    then lower the front).
// Print floor down (as exported), no supports. Units mm, same frame as dog-battery-tub-v3.scad.
include <dog-power-common.scad>
$fn=40;
// boost converter: DEFAULT SIZE until the real board is measured (seller page lists no drawing).
// Edit these 3 numbers from a grid-sheet photo and re-export: [across the dog (y), front-back (x), PCB thick].
boost=[32,18,1.6];
c=0.75;                    // wiggle room per side (owner's printer: holes and pockets print small)
fl=1.2;                    // tray floor
wt=1.2;                    // snap wall thickness
rail=0.8;                  // rails under the board edges: room for solder bumps underneath
lip=1.0; lip_t=1.0;        // lips hook 0.25 over the board after the wiggle room
z0=base_t;                 // tray bottom sits on the tub floor
gap=0.3;                   // tray to tub walls
// charger pocket (x along the board)
tp_x1=bay_x[1]-gap; tp_x0=tp_x1-tp[0]-2*c;             // front is open: the USB-C socket sits at the front wall
tp_y=[tp_cy-tp[1]/2-c, tp_cy+tp[1]/2+c];
// boost pocket (long side across the dog)
bx1=tp_x0-wt; bx0=bx1-boost[1]-2*c; bcy=0;
by=[bcy-boost[0]/2-c, bcy+boost[0]/2+c];
tray_x0=bay_x[0]+gap;
// ear block over the 2 posts
eb_x=[posts[0][0]-5, posts[0][0]+5]; eb_y=[-in_w/2+gap, tp_y[0]-wt+0.01]; eb_top=post_top+1.8;
module snap_walls(xa,xb,ya,yb,top) for(s=[0,1]) {
  translate([xa+2,s==0 ? ya-wt : yb,z0]) cube([xb-xa-4,wt,top-z0+lip_t]);
  translate([xa+2, s==0 ? ya : yb-lip, top]) hull() {                 // lip with a lead-in slope on top
    translate([0, s==0 ? -0.01 : 0, 0]) cube([xb-xa-4,lip+0.01,0.2]);
    translate([0, s==0 ? -0.01 : lip, lip_t-0.01]) cube([xb-xa-4,0.01,0.01]);
  }
}
tp_top=z0+fl+rail+tp[2]+0.2;             // underside of the lips
b_top=z0+fl+rail+boost[2]+0.2;
module tray() difference() {
  union() {
    translate([tp_x0-wt,tp_y[0]-wt,z0]) cube([tp_x1-tp_x0+wt,tp_y[1]-tp_y[0]+2*wt,fl]);     // charger floor
    translate([tray_x0,-in_w/2+gap,z0]) cube([bx1-tray_x0+wt,in_w-2*gap,fl]);                // boost floor (full width)
    translate([tp_x0-wt,tp_y[0]-wt,z0]) cube([wt,tp_y[1]-tp_y[0]+2*wt,tp_top-z0-1]);          // charger back stop (low)
    snap_walls(tp_x0,tp_x1,tp_y[0],tp_y[1],tp_top);
    for(y=[tp_y[0]+1,tp_y[1]-1-1.5]) translate([tp_x0,y,z0]) cube([tp_x1-tp_x0,1.5,fl+rail]); // charger rails
    // boost: snap walls on the two long sides (front and back), stops at the ends
    for(s=[0,1]) {
      translate([s==0 ? bx0-wt : bx1,by[0]+2,z0]) cube([wt,by[1]-by[0]-4,b_top-z0+lip_t]);
      translate([s==0 ? bx0 : bx1-lip, by[0]+2, b_top]) hull() {
        translate([s==0 ? -0.01 : 0,0,0]) cube([lip+0.01,by[1]-by[0]-4,0.2]);
        translate([s==0 ? -0.01 : lip,0,lip_t-0.01]) cube([0.01,by[1]-by[0]-4,0.01]);
      }
    }
    for(sy=[-1,1]) translate([bx0, sy>0 ? by[1] : by[0]-wt, z0]) cube([bx1-bx0,wt,fl+rail+boost[2]-0.4]);  // end stops
    for(x=[bx0+1,bx1-1-1.5]) translate([x,by[0],z0]) cube([1.5,by[1]-by[0],fl+rail]);                  // boost rails
    translate([eb_x[0],eb_y[0],z0]) cube([eb_x[1]-eb_x[0],eb_y[1]-eb_y[0],eb_top-z0]);           // ear block
    translate([tray_x0-1.2+0.3,-hook_slot[0]/2+1,z0]) cube([1.2-0.3+0.01,hook_slot[0]-2,fl]);          // rear tongue
  }
  for(p=posts) translate([p[0],p[1],z0-1]) {
    cylinder(d=post_d+2*0.5,h=post_top-z0+1);                    // pocket over each post (0.5 per side)
    cylinder(d=m2_free,h=eb_top-z0+2);                          // M2 screw hole
  }
  translate([bx0+3,by[0]+3,z0-1]) cube([bx1-bx0-6,by[1]-by[0]-6,fl+2]);   // air window under the boost
}
// keep the tray inside the bay's rounded corners (0.3 gap), tongue excepted
intersection() {
  tray();
  union() {
    translate([(bay_x[0]+bay_x[1])/2,0,0]) hull() for(sx=[-1,1],sy=[-1,1])
      translate([sx*((bay_x[1]-bay_x[0])/2-2.5),sy*(in_w/2-2.5),0]) cylinder(r=2.5-gap,h=tub_h);
    translate([bay_x[0]-2,-hook_slot[0]/2,0]) cube([3,hook_slot[0],tub_h]);
  }
}
// --- checks ---
assert(tp_x0-wt>bx1-0.01,"Charger and boost pockets don't overlap");
assert(bx0-wt>=tray_x0,"Boost pocket inside the tray");
assert(by[0]-wt>=-in_w/2+gap-0.01 && by[1]+wt<=in_w/2-gap+0.01,"Boost pocket inside the tub walls");
assert(tp_y[1]+wt<=in_w/2-gap+0.01,"Charger snap wall clear of the tub wall");
assert(tp_y[0]-wt>=sw_y+sw_body[1]/2+0.2,"Charger pocket clear of the toggle body");
assert(eb_x[1]<=bay_x[1]-sw_body[0]-0.5,"Ear block behind the toggle body");
assert(eb_x[0]>=bx1+wt-0.01,"Ear block in front of the boost pocket");
for(p=posts) assert(p[1]-post_d/2-0.5>=eb_y[0]-0.01 && p[1]+post_d/2+0.5<=eb_y[1]-0.01+0.4,"Posts inside the ear block");
assert(eb_top-post_top>=1.6,"1.6mm+ of ear on top of each post");
assert(max(tp_top,b_top)+lip_t<=tub_h-1.5,"Snap walls 1.5mm+ below the body floor");
assert(usb_z0<=z0+fl+rail+tp[2] && usb_z0+usb_open[1]>=z0+fl+rail+tp[2]+3.3+0.5,"USB-C socket (on top of the board) inside the front opening");
echo(charger_pocket=[tp_x0,tp_x1,tp_y], boost_pocket=[bx0,bx1,by], boost_max=[by[1]-by[0]-2*c, bx1-bx0-2*c], tray_len=tp_x1-tray_x0, board_top_z=z0+fl+rail+tp[2]);
