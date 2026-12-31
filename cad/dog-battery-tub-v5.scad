// Dog battery tub V5 "round tummy" (2026-12-31): one protected 18650 cell in the middle, with its helpers around it.
// Replaces Battery tub V3 + Power tray V1 (their charger and boost pockets do not fit the parts on the current order list).
// V4 is not used: it was the 2-cell design that was reverted on 2026-12-08.
//  - Keystone 1042P holder flat on the floor, cell centred under the dog. The holder is polarized: a cell put in backwards does not connect.
//  - Boost converter (Pololu U3V40F5) stands on edge beside the cell, behind paw-print air vents.
//  - USB-C charger (Adafruit 4410) snaps onto two rails at the front, socket through the front wall.
//  - Toggle switch (E-Switch 100SP1) through the front wall. No separate tray, no inserts in the tub.
//  - The 4 screw tabs are where V2/V3 had them, so Body V9 does not change. The body floor holds the cell down.
//  - The belly edges start at 45 degrees and curve up, so it prints open side UP with no supports.
// Sizes come from maker drawings/CAD, NOT from parts in hand. Print the front end first (see FRONT_TEST) and try the real parts.
// Units mm, whole-dog x/y. z=0 = tub bottom (whole dog: translate([0,0,-tub_h])).
include <dog-puppy2-common.scad>
$fn=48;
FRONT_TEST=false;                         // true: only the front 30mm, a quick fit test for the charger and the switch
FIT_CHECK_PARTS=false;                    // true: export the parts it holds instead of the tub (for the fit script)
base_t=1.6; wall_t=1.6; front_t=2.5; r=6;
in_w=37.3; ix0=-58.4; ix1=63.7;           // inside size, same as V3
x0=ix0-wall_t; x1=ix1+front_t; out_w=in_w+2*wall_t;
// --- parts ---
cell=[68.8,18.7];                         // protected LG MJ1 from Illumn (length, diameter)
hold=[77.05,20.65,14.95]; hold_tab=[86.4,6.4]; cell_axis=9.3;   // Keystone 1042P: body, end to end over the solder tabs, cell axis above its base
hold_cx=-3;
chg=[22.86,19.05,1.57]; chg_h=6.37; usb_out=1.12;   // Adafruit 4410, from Adafruit's own CAD file
boost=[15.3,15.3,5.6];                    // Pololu U3V40F5 without its header pins
sw=[12.7,8.89+3.96,6.86]; sw_hole=6.6;    // E-Switch body: width, depth with lugs, height
// --- places ---
tub_h=base_t+cell_axis+cell[1]/2+1.1;     // 1.1 spare over the cell
c=0.5;                                    // wiggle room per side
chg_z=11.8; chg_x1=ix1-usb_out-0.2; chg_x0=chg_x1-chg[0]; chg_yo=in_w/2-0.5; chg_y=[chg_yo-chg[1]-2*c, chg_yo];
chg_cy=(chg_y[0]+chg_y[1])/2; usb_open=[13,8]; usb_z=chg_z+3.2;
sw_y=chg_y[0]-1.2-0.35-sw[0]/2; sw_z=15;
div_y=hold[1]/2+0.4; div_t=1.0;
bst_x=[6,6+boost[0]+1.2]; bst_z=5.0; bst_y=[div_y+div_t, div_y+div_t+boost[2]+0.9];
tab=[8,6,2.4]; tab_x=20; tab_y=22.0; tab_hole=2.9;
prof=[[0,8,3.6],[3,5,1.1],[6,2.4,0.2],[10,0,0]];        // [height, end inset, side inset]: the round tummy
module rslice(xa,xb,w,rr,z) translate([(xa+xb)/2,0,z]) linear_extrude(0.01) offset(r=rr) square([xb-xa-2*rr,w-2*rr],center=true);
r_in=2.5;                                 // inside corners are tighter so the switch body fits beside the wall
module belly(o_side,o_front,z_up,top) {                   // stacked slices; o_* = wall thickness to take off
  p=prof; n=len(p);
  for(i=[0:n-2]) hull() for(k=[i,i+1]) rslice(x0+p[k][1]+o_side, x1-p[k][1]-o_front, out_w-2*p[k][2]-2*o_side, (o_side>0 ? r_in : r), p[k][0]+z_up);
  hull() { rslice(x0+o_side,x1-o_front,out_w-2*o_side,(o_side>0 ? r_in : r),p[n-1][0]+z_up); rslice(x0+o_side,x1-o_front,out_w-2*o_side,(o_side>0 ? r_in : r),top-0.01); }
}
module paw(s=1) scale(s) { translate([0,-1.6]) scale([1.25,1]) circle(d=5); for(a=[-54,-18,18,54]) translate([4.9*sin(a),-1.6+4.9*cos(a)]) circle(d=2.1); }
module screw_tab(sx,sy) translate([sx*tab_x,0,0]) mirror([0,sy<0?1:0,0]) {
  translate([-tab[0]/2,out_w/2-1,tub_h-tab[2]]) cube([tab[0],tab[1],tab[2]]);
  for(s=[-1,1]) translate([s>0 ? tab[0]/2-1.2 : -tab[0]/2,0,0]) hull() {      // cheek ribs: the tab prints without supports
    translate([0,out_w/2-1,tub_h-tab[2]-0.01]) cube([1.2,tab[1],0.01]); translate([0,out_w/2-1,tub_h-tab[2]-tab[1]]) cube([1.2,0.5,0.01]); }
}
module insides() {
  // holder pocket: a wall on the boost side, short ribs on the other, end stops beside the solder tabs
  translate([bst_x[0]-3,div_y,base_t-0.5]) cube([bst_x[1]-bst_x[0]+6,div_t,17]);
  for(x=[-32,-14]) translate([x,div_y,base_t-0.5]) cube([10,div_t,6]);
  for(x=[-32,-4,20]) translate([x,-div_y-div_t,base_t-0.5]) cube([10,div_t,6]);
  for(s=[-1,1],sy=[-1,1]) translate([hold_cx+s*(hold[0]/2+c)+(s<0?-1.2:0), sy>0 ? 5.2 : -8.2, base_t-0.5]) cube([1.2,3,4]);
  // boost slot: shelf and two end stops (front stop is low so the wires come out toward the front)
  translate([bst_x[0]-1.2,div_y+0.5,base_t-0.5]) cube([bst_x[1]-bst_x[0]+2.4,in_w/2-div_y,bst_z-base_t+0.5]);
  translate([bst_x[0]-1.2,div_y+0.5,base_t]) cube([1.2,in_w/2-div_y,14]);
  translate([bst_x[1],div_y+0.5,base_t]) cube([1.2,in_w/2-div_y,6.5]);
  // charger rails (solid down to the floor), snap wall on the switch side, fixed lip on the tub-wall side
  translate([44,chg_y[0]-1.2,base_t-0.5]) cube([ix1-44+0.5,2.7,chg_z-base_t+0.5]);
  translate([44,chg_y[1]-1.6,base_t-0.5]) cube([ix1-44+0.5,4,chg_z-base_t+0.5]);
  translate([46,chg_y[0]-1.2,base_t]) cube([12,1.2,chg_z+chg[2]+0.3+1.0-base_t]);
  translate([46,chg_y[0]-0.01,chg_z+chg[2]+0.3]) hull() { cube([12,0.9,0.2]); translate([0,0,0.99]) cube([12,0.01,0.01]); }
  translate([46,chg_y[1]-0.9,chg_z+chg[2]+0.3]) hull() { translate([0,0,0]) cube([12,3,0.2]); translate([0,0.9,1.4]) cube([12,2,0.01]); }
  // back stops: take the push when a cable goes in
  translate([chg_x0-0.4-2.8,5.0,base_t-0.5]) cube([2.8,3.6,chg_z+chg[2]-base_t+0.5]);
  translate([chg_x0-0.4-2.8,chg_y[1]-4,base_t-0.5]) cube([2.8,8,chg_z+chg[2]-base_t+0.5]);
}
module tub() difference() {
  union() {
    difference() { belly(0,0,0,tub_h); belly(wall_t,front_t,base_t,tub_h+1); }
    intersection() { insides(); belly(0.4,0.4,0.01,tub_h-0.6); }
    for(sx=[-1,1],sy=[-1,1]) screw_tab(sx,sy);
  }
  for(sx=[-1,1],sy=[-1,1]) translate([sx*tab_x,sy*tab_y,-1]) cylinder(d=tab_hole,h=tub_h+2);
  // holder pegs go through the floor; trim them flush underneath (all 4 corners cut, so either way round fits)
  for(sx=[-1,1],sy=[-1,1]) { translate([hold_cx+sx*27.6,sy*8,-1]) cylinder(d=4.6,h=4); translate([hold_cx+sx*35.8,sy*8,-1]) cylinder(d=2.6,h=4); }
  translate([ix1-1,chg_cy,usb_z]) rotate([0,90,0]) linear_extrude(front_t+2) offset(r=2.5) square([usb_open[1]-5,usb_open[0]-5],center=true);
  translate([2,0,-0.01]) mirror([1,0,0]) rotate([0,0,90]) linear_extrude(0.45) paw(2.0);          // paw print on the tummy
  translate([ix1-1,sw_y,sw_z]) rotate([0,90,0]) cylinder(d=sw_hole,h=front_t+2);
  for(sy=[-1,1]) translate([(bst_x[0]+bst_x[1])/2,sy*(out_w/2+0.5),13.4]) rotate([sy>0?90:-90,0,0]) mirror([0,sy<0?1:0,0]) linear_extrude(2.6) paw(1.15);
}
module parts() {
  translate([hold_cx,0,base_t+hold[2]/2+0.01]) difference() { cube([hold[0],hold[1],hold[2]],center=true); translate([0,0,2]) cube([hold[0]-4,18.8,hold[2]],center=true); }
  translate([hold_cx,0,base_t+0.2]) cube([hold_tab[0],hold_tab[1],0.3],center=true);
  translate([hold_cx,0,base_t+cell_axis]) rotate([0,90,0]) cylinder(d=cell[1],h=cell[0],center=true);
  translate([bst_x[0]+0.6,bst_y[0]+0.3,bst_z+0.05]) cube([boost[0],boost[2],boost[1]]);
  translate([chg_x0,chg_cy-chg[1]/2,chg_z+0.05]) cube(chg);
  translate([chg_x0,chg_cy-4.0,chg_z+0.05]) cube([8.2,8,6.37]);
  translate([chg_x1-6.8,chg_cy-4.47,chg_z+0.05+1.57]) cube([6.8+usb_out,8.94,3.26]);
  translate([ix1-sw[1]-0.05,sw_y-sw[0]/2,sw_z-sw[2]/2]) cube([sw[1],sw[0],sw[2]]);
  translate([ix1-0.1,sw_y,sw_z]) rotate([0,90,0]) cylinder(d=6.35,h=8.89);
}
if(FIT_CHECK_PARTS) parts();
else if(FRONT_TEST) intersection() { tub(); translate([36,-60,-1]) cube([60,120,60]); }
else tub();
// --- checks ---
assert(tab_y-tab_hole/2>=out_w/2+0.25-0.001,"Tab holes outside the tub wall");
assert(tab_y+tab[1]/2<=body_inner_w/2+body_wall_t,"Tabs inside the body outline");
assert(out_w/2+3<=leg_in_y,"Legs 3mm+ outside the tub");
assert(bst_y[1]<=in_w/2,"Boost slot inside the side wall");
assert(sw_y-sw[0]/2>=-in_w/2+0.4,"Switch inside the side wall");
assert(usb_z+usb_open[1]/2<=tub_h-1.6,"1.6mm of wall above the USB opening");
assert(chg_z+chg_h<=tub_h-1.5,"Charger 1.5mm+ below the body floor");
assert(bst_z+boost[1]<=tub_h-0.5,"Boost below the body floor");
assert(ix1-sw[1]>=hold_cx+hold[0]/2+5,"Room for wires between the holder and the switch");
echo(tub_h=tub_h,standing_clearance=35.6-tub_h,usb=[chg_cy,usb_z],sw=[sw_y,sw_z],chg_x=[chg_x0,chg_x1],boost_y=bst_y,len=x1-x0);
