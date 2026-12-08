// Dog battery tub V4 (2026-12-08): the 2S "power belly". Lets all four legs move at once.
// Changes from V3:
//  - Battery pocket for a 2S 7.4V 1000mAh LiPo (71 x 35 x 12, seller numbers) instead of the 1S 3000mAh.
//    3mm taller (15.6) and 12mm longer at the front. The 4 screw tabs are exactly where V2/V3 had them,
//    so Body V9 does not change.
//  - The bay holds a 5V 5A UBEC (on Power tray V2) and the ON/OFF toggle. No USB charger board any more:
//    the pack charges through its own balance plug with a 2S USB balance charger.
//  - Charge window in the left (-y) side wall: the balance plug parks behind it; pull it out to charge.
//  - Front wall: toggle hole only.
// Wires: battery power lead + balance lead over the notch in the middle wall. 5V + GND + battery-sense
// go up through the body floor hole (Body V9, x 36..44), which sits over the bay.
// Fit: 4 M2 x 5 up into the body's M2 x 3 floor inserts, like V2/V3.
// Print open side UP (as exported), no supports. Units mm, whole-dog x/y; z=0 = tub bottom here.
include <dog-power2-common.scad>
$fn=48;
module rbox(s,rr,h) hull() for(sx=[-1,1],sy=[-1,1]) translate([sx*(s[0]/2-rr),sy*(s[1]/2-rr),0]) cylinder(r=rr,h=h);
module xbox(xa,xb,w,rr,h) translate([(xa+xb)/2,0,0]) rbox([xb-xa,w],rr,h);
out_w=in_w+2*wall_t;
module tub() difference() {
  union() {
    hull() {
      translate([0,0,2]) xbox(x0,x1,out_w,r,tub_h-2);
      xbox(x0+2,x1-2,out_w-4,r-2,2);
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
  translate([bat_x[1]-1,-lead_notch[0]/2,tub_h-lead_notch[1]]) cube([div_t+2,lead_notch[0],lead_notch[1]+1]);   // lead notch
  translate([bat_x[1]+div_t-1.2,ub_y0+(ub_y1-ub_y0)/2-hook_slot[0]/2,base_t]) cube([1.2+0.01,hook_slot[0],hook_slot[1]]);  // tray hook slot
  translate([bay_x[1]-1,sw_y,sw_z]) rotate([0,90,0]) cylinder(d=sw_hole,h=front_t+2);                         // toggle bushing
  translate([cw_x,-in_w/2+1,cw_z0+cw[1]/2]) rotate([90,0,0]) linear_extrude(wall_t+2)                         // charge window
    offset(r=2.5) square([cw[0]-5,cw[1]-5],center=true);
  for(i=[0:vent_n-1]) translate([vent[0][0]+i*(vent[0][1]-vent[0][0])/(vent_n-1)-vent_w/2,vent[1][0],-1])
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
assert(abs(sw_y)+sw_body[1]/2<=in_w/2,"Toggle body inside the walls");
assert(sw_z+sw_body[2]/2<=tub_h-0.5,"Toggle body below the body floor");
assert(ub_x1+twt+gap<=bay_x[1]-sw_body[0]-0.3+0.01,"UBEC pocket ends behind the toggle body");
for(p=posts) assert(p[1]-post_d/2>=sw_y+sw_body[1]/2+0.5 && p[1]+post_d/2<=in_w/2 && p[0]+post_d/2<=bay_x[1] && p[0]-post_d/2>=ub_x1+twt+gap,"Posts beside the toggle, in front of the UBEC");
assert(ub_y0-twt-(-in_w/2)>=11,"11mm+ channel beside the UBEC for the balance plug");
assert(cw_x-cw[0]/2>=bay_x[0]+1 && cw_x+cw[0]/2<=ub_x1,"Charge window opens onto the plug channel");
assert(cw_z0+cw[1]<=tub_h-tab[2]-1.0 || abs(cw_x)-cw[0]/2>tab_x+tab[0]/2+1 || abs(cw_x)+cw[0]/2<tab_x-tab[0]/2-1,"Charge window clear of the screw tabs");
assert(cw_z0+cw[1]<=tub_h-1.5,"1.5mm of wall above the charge window");
echo(tub_len=x1-x0, tub_x=[x0,x1], out_w=out_w, tub_h=tub_h, bay=bay_x, battery_centre_x=(bat_x[0]+bat_x[1])/2, ubec_pocket=[ub_x0,ub_x1,ub_y0,ub_y1], channel_w=ub_y0-twt+in_w/2);
