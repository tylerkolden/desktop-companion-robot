// Dog battery tub V3 (2026-12-08): the dog's "power belly". Battery tub V2 made longer, with a front bay
// for the battery's helpers: a USB-C charger (TP4056), a 5V boost converter and an ON/OFF toggle switch.
//  - The battery pocket is the same size as V2 (65 x 36 x 10 battery + wiggle room), moved back so the
//    tub runs under the whole body. The 4 screw tabs are exactly where V2 had them (same body inserts),
//    so Body V9 does not change.
//  - A wall with a wire notch splits the battery from the front bay.
//  - Front wall (under the chin, 2.5 thick): a USB-C opening for the charger and a 6.6mm hole for a
//    mini toggle switch (MTS-101 style: 6mm bushing, about 13 x 8 x 10 body behind the panel).
//  - The charger and boost ride on a separate POWER TRAY (dog-power-tray-v1.scad) that screws to 2 posts
//    with M2 x 4 brass inserts (M2 x 5 screws), and hooks into a slot at the bottom of the middle wall.
//    The tray is small and quick to reprint if a board turns out a different size.
//  - Vent slots in the bay floor under the boost converter (it gets warm when the legs work hard).
// Wires: battery lead through the middle-wall notch to the charger; 5V, GND and the battery-sense wire
// go up through the body floor hole (Body V9, x 36..44) which sits over the bay.
// Fit: tub screws under the body with 4 M2 x 5 up into the M2 x 3 floor inserts, like V2.
// Print open side UP (as exported), no supports. Units mm, whole-dog x/y; z=0 = tub bottom here
// (whole dog: translate([0,0,-tub_h]) puts the tub top against the body floor).
include <dog-power-common.scad>
$fn=48;
module rbox(s,rr,h) hull() for(sx=[-1,1],sy=[-1,1]) translate([sx*(s[0]/2-rr),sy*(s[1]/2-rr),0]) cylinder(r=rr,h=h);
module xbox(xa,xb,w,rr,h) translate([(xa+xb)/2,0,0]) rbox([xb-xa,w],rr,h);
out_w=in_w+2*wall_t;
module tub() difference() {
  union() {
    hull() {                                            // body: rounded bottom edge, cute belly
      translate([0,0,1.5]) xbox(x0,x1,out_w,r,tub_h-1.5);
      xbox(x0+1.5,x1-1.5,out_w-3,r-1.5,1.5);
    }
    for(sx=[-1,1],sy=[-1,1]) translate([sx*tab_x-tab[0]/2, sy>0 ? out_w/2-1 : -out_w/2-tab[1]+1, tub_h-tab[2]]) cube([tab[0],tab[1],tab[2]]);
  }
  translate([0,0,base_t]) xbox(bat_x[0],bat_x[1],in_w,2.5,tub_h);                  // battery pocket
  translate([0,0,base_t]) difference() {                                           // bay, minus the 2 insert posts
    xbox(bay_x[0],bay_x[1],in_w,2.5,tub_h);
    for(p=posts) translate([p[0],p[1],-1]) cylinder(d=post_d,h=post_top-base_t+1);
  }
  for(p=posts) translate([p[0],p[1],post_top-ins_depth]) cylinder(d=ins_hole,h=ins_depth+1);
  for(sx=[-1,1],sy=[-1,1]) translate([sx*tab_x,sy*tab_y,-1]) cylinder(d=tab_hole,h=tub_h+2);
  translate([bat_x[1]-1,-lead_notch[0]/2,tub_h-lead_notch[1]]) cube([div_t+2,lead_notch[0],lead_notch[1]+1]);       // lead notch
  translate([bat_x[1]+div_t-1.2,-hook_slot[0]/2,base_t]) cube([1.2+0.01,hook_slot[0],hook_slot[1]]);              // tray hook slot (1.2 deep, the wall stays closed)
  translate([bay_x[1]-1,tp_cy,usb_z0+usb_open[1]/2]) rotate([0,90,0]) linear_extrude(front_t+2)                   // USB-C opening
    offset(r=2) square([usb_open[1]-4,usb_open[0]-4],center=true);
  translate([bay_x[1]-1,sw_y,sw_z]) rotate([0,90,0]) cylinder(d=sw_hole,h=front_t+2);                              // toggle bushing
  for(i=[0:vent_n-1]) translate([vent[0][0]+i*(vent[0][1]-vent[0][0])/(vent_n-1)-vent_w/2,vent[1][0],-1])         // vents
    hull() for(y=[0,vent[1][1]-vent[1][0]]) translate([vent_w/2,y,0]) cylinder(d=vent_w,h=base_t+2,$fn=16);
}
tub();
// --- checks ---
body_x=[-60,60];
assert(abs(tab_y)-tab_hole/2>=out_w/2+0.25-0.001,"Tab holes outside the tub wall");
assert(tab_y+tab[1]/2<=body_inner_w/2+body_wall_t,"Tabs inside the body outline");
assert(out_w/2+3<=leg_in_y,"Legs 3mm+ outside the tub");
assert(x0>=body_x[0]-0.01,"Tub rear end inside the body's rear end");
for(sx=[-1,1]) assert(sx*tab_x-tab[0]/2>=x0+r && sx*tab_x+tab[0]/2<=x1-r,"Tabs on the straight part of the tub");
assert(bay_x[0]<=36 && bay_x[1]>=44,"Body floor wire hole (x 36..44) is over the bay");
assert(abs(tp_cy)+usb_open[0]/2+1<=in_w/2,"USB-C opening inside the side walls");
assert(abs(sw_y)+sw_body[1]/2<=in_w/2 && sw_y+sw_body[1]/2<tp_cy-tp[1]/2-0.75-1.2-0.5,"Toggle body beside the charger, inside the walls");
assert(sw_z+sw_body[2]/2<=tub_h-0.5,"Toggle body below the body floor");
assert(usb_z0+usb_open[1]<=tub_h-1.2,"1.2mm of wall above the USB opening");
for(p=posts) assert(p[0]-post_d/2>=bay_x[1]-tp[0]-0.75-1.2-3.5-0.01-0.5 && p[0]+post_d/2<=bay_x[1]-sw_body[0]-0.3,"Posts behind the toggle body");
for(p=posts) assert(abs(p[1])+post_d/2<=in_w/2,"Posts inside the walls");
echo(tub_len=x1-x0, tub_x=[x0,x1], out_w=out_w, tub_h=tub_h, bay=bay_x, bay_len=bay_x[1]-bay_x[0], battery_centre_x=(bat_x[0]+bat_x[1])/2);
