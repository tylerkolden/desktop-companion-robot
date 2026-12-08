// Shared numbers for the power belly (Battery tub V3 + Power tray V1), 2026-12-08.
// Units mm. x/y = whole-dog x/y; z = 0 at the tub bottom (tub top = body underside).
include <dog-puppy2-common.scad>
bat=[65,36,10];                          // battery, from the owner's grid photos (+/-1mm)
pocket=[bat[0]+2.5, bat[1]+1.3];         // same wiggle room as V2
wall_t=1.6; base_t=1.6; r=6;
in_h=bat[2]+1.0; tub_h=in_h+base_t;      // 12.6, same height as V2: lie-flat pose unchanged
in_w=pocket[1];                          // 37.3 inside, the whole tub is one width
bat_x=[-58.4, -58.4+pocket[0]];          // battery pocket, x range (rear end 1.6 inside the body's rear end)
div_t=1.6; bay_x=[bat_x[1]+div_t, 63.7]; front_t=2.5;
x0=bat_x[0]-wall_t; x1=bay_x[1]+front_t; // outside ends
tab=[7,6,2.4]; tab_y=22.0; tab_x=20; tab_hole=2.9;   // same as V2 (dog-body-v9.scad tub_pts)
lead_notch=[11,6];                       // in the middle wall, top edge: battery plug + wires pass over
// --- what lives in the bay (shared with dog-power-tray-v1.scad) ---
tp=[28,17,1.6];                          // TP4056 USB-C charger board (28 x 17, seller listings), long side along x
tp_cy=7.9;                               // its centre line (y): USB-C opening is centred here
usb_open=[14,9.0]; usb_z0=base_t+0.6;    // opening for the USB-C plug body (overmold ~12.5 x 6.5) + room
sw_y=-10; sw_hole=6.6; sw_body=[10.5,13.5,8.5];  // toggle: bushing hole, body behind the panel (depth x, width y, height z)
sw_z=base_t+sw_body[2]/2+0.3;           // bushing centre height: body sits just off the floor
post_d=5.6; post_top=base_t+4.0; ins_hole=3.4; ins_depth=5.0;   // M2 x 4 insert from the top, 0.6 floor left under it
posts=[[bay_x[1]-23,-6.0],[bay_x[1]-23,-14.4]];   // behind the toggle body, 8.4 apart
hook_slot=[16,1.6+0.4];                  // slot in the bottom of the middle wall for the tray's rear tongue (width y, height z)
vent=[[14,32],[-13,13]]; vent_w=1.6; vent_n=6;     // floor vents under the boost converter
