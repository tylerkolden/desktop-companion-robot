// Shared numbers for the 2S power belly (Battery tub V4 + Power tray V2), 2026-12-08.
// Battery: OVONIC 2S 7.4V 1000mAh 50C, JST (RCY) power plug + JST-XH 3-pin balance plug.
//   Seller size 71 x 35 x 12 mm, 57 g (ampow.com spec list). NOT measured yet: check on the grid sheet.
// 5V supply: SoloGood 5V 5A UBEC, seller size 43 x 21 x 8 mm, 18 g. NOT measured yet.
// Units mm. x/y = whole-dog x/y; z = 0 at the tub bottom (tub top = body underside).
include <dog-puppy2-common.scad>
bat=[71,35,12];                          // 2S pack (seller numbers)
pocket=[bat[0]+2.0, 37.3];               // 1mm/side along, 1.15/side across (width is fixed by the V9 tab holes)
wall_t=1.6; base_t=1.6; r=6;
in_h=bat[2]+2.0; tub_h=in_h+base_t;      // 15.6: 3mm taller than V3, room for a fatter pack + foam pad
in_w=pocket[1];
bat_x=[-58.4, -58.4+pocket[0]];          // battery pocket (rear end 1.6 inside the body's rear end, like V3)
div_t=1.6; front_t=2.5;
// UBEC pocket (tray) runs along x on the +y side; the toggle sits in front of the -y side.
ubec=[43,21,8];                          // length x, width y, height z
c=0.75;                                  // wiggle room per side
twt=1.2;                                 // tray wall
gap=0.3;                                 // tray to tub walls
ub_len=ubec[0]+2*c+2*twt;                // 46.9 outside the end stops
sw_zone=11.3;                            // toggle body depth behind the front wall (10.5) + room
bay_x=[bat_x[1]+div_t, bat_x[1]+div_t+gap+ub_len+gap+sw_zone];
x0=bat_x[0]-wall_t; x1=bay_x[1]+front_t;
tab=[7,6,2.4]; tab_y=22.0; tab_x=20; tab_hole=2.9;   // same as V2/V3 (dog-body-v9.scad tub_pts)
lead_notch=[11,6];                       // in the middle wall, top edge: power plug + balance plug pass over
// toggle switch (MTS-101 style): 6mm bushing, body behind the panel (depth x, width y, height z)
sw_y=-10; sw_hole=6.6; sw_body=[10.5,13.5,8.5];
sw_z=base_t+sw_body[2]/2+0.3;
// UBEC pocket y range (inside): against the +y wall
ub_y1=in_w/2-gap-twt; ub_y0=ub_y1-ubec[1]-2*c;
ub_x0=bay_x[0]+gap+twt; ub_x1=ub_x0+ubec[0]+2*c;
// insert posts: beside the toggle, +y side of the front zone
post_d=5.6; post_top=base_t+4.0; ins_hole=3.4; ins_depth=5.0;
posts=[[bay_x[1]-5.8,1.5],[bay_x[1]-5.8,11.5]];
hook_slot=[12,1.6+0.4];                  // slot in the bottom of the middle wall for the tray's rear tongue
// charge window: balance plug parks in the -y channel beside the UBEC and is pulled out through this side-wall window
cw=[16,8.5]; cw_x=bay_x[0]+14; cw_z0=base_t+2.0;    // length (x), height (z), window centre x, bottom z
vent=[[ub_x0+6,ub_x1-6],[ub_y0+4,ub_y1-4]]; vent_w=1.6; vent_n=7;
