// Picture for the power belly (2026-12-08, not printed): Body V9 + Battery tub V3 + Power tray V1, seen from below the chin.
include <dog-power-common.scad>
module S(f) import(str("stl/",f,".stl"));
color("dimgray") S("dog-body-v9");
translate([0,0,-tub_h]) {
  color("orange") S("dog-battery-tub-v3");
  color("seagreen") S("dog-power-tray-v1");
  color("navy") translate([bat_x[0]+1.2,-18,base_t+0.2]) cube([65,36,10]);
  color("royalblue") translate([bay_x[1]-0.3-28.75,tp_cy-8.5,base_t+2]) cube([28,17,1.6]);
  color("silver") translate([bay_x[1]-0.3-0.75-7.3,tp_cy-4.5,base_t+3.6]) cube([7.5,9,3.3]);
  color("purple") translate([13.95,-16,base_t+2]) cube([18,32,1.6]);
  color("gray") translate([bay_x[1]-sw_body[0],sw_y-6.5,base_t+0.3]) cube([10.5,13,8]);
  color("gray") translate([bay_x[1],sw_y,sw_z]) rotate([0,90,0]) cylinder(d=6,h=9,$fn=24);
  color("black") translate([bay_x[1]+8,sw_y,sw_z]) rotate([0,70,0]) cylinder(d=2.5,h=10,$fn=12);
}
for(sx=[-1,1],sy=[-1,1]) color([1,0.95,0.86]) mirror([0,sy<0?1:0,0]) translate([sx*shaft_x,leg_out_y,shaft_z]) rotate([90,0,0]) S("leg-v8");
