// Picture for the 2S power belly (2026-12-08, not printed): Body V9 + Battery tub V4 + Power tray V2, seen from below.
include <dog-power2-common.scad>
module S(f) import(str("stl/",f,".stl"));
color("dimgray") S("dog-body-v9");
translate([0,0,-tub_h]) {
  color("orange") S("dog-battery-tub-v4");
  color("seagreen") S("dog-power-tray-v2");
  color("navy") translate([bat_x[0]+1,-bat[1]/2,base_t+0.2]) cube(bat);                                   // 2S pack
  color("purple") translate([ub_x0+c,ub_y0+c,base_t+1.2]) cube(ubec);                                      // UBEC
  color("white") translate([cw_x-5,-in_w/2+1,base_t+2.5]) cube([10,5.8,4.8]);                              // balance plug parked
  color("gray") translate([bay_x[1]-sw_body[0],sw_y-sw_body[1]/2,base_t+0.3]) cube(sw_body);
  color("gray") translate([bay_x[1],sw_y,sw_z]) rotate([0,90,0]) cylinder(d=6,h=9,$fn=24);
  color("black") translate([bay_x[1]+8,sw_y,sw_z]) rotate([0,70,0]) cylinder(d=2.5,h=10,$fn=12);
}
for(sx=[-1,1],sy=[-1,1]) color([1,0.95,0.86]) mirror([0,sy<0?1:0,0]) translate([sx*shaft_x,leg_out_y,shaft_z]) rotate([90,0,0]) S("leg-v8");
