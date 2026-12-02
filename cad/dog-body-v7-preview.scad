// Picture for Body V7 + Deck V6 + battery tub (not printed). Deck lifted 25mm so you can see inside.
include <dog-puppy2-common.scad>
explode=25;
module S(f) import(str("stl/",f,".stl"));
color("dimgray") S("dog-body-v7");
translate([0,0,deck_z+explode]) {
  color("khaki") S("dog-deck-v6");
  color("red") translate([37-11,-14-8.25,4.5]) cube([22,16.5,10.5]);                 // red wiring block
  color("darkgreen") translate([28.3,3,14]) cube([17.8,21,1.2]);                    // XIAO board
  color("silver") translate([37.2-4.5,21,15.2]) cube([9,4.5,3.2]);                  // USB-C
  color("black") for(sx=[-1,1]) translate([37.2+sx*7.62-1.27,4.6,14-2.5]) cube([2.54,17.78,2.5]);   // header plastic
  for(sx=[-1,1],p=[0,3,4]) color(p==0?"red":p==3?"blue":"yellow") translate([37.2+sx*7.62-1.3,4.6+(sx>0?p:6-p)*2.54,14-2.5-14]) cube([2.6,2.54,14]);  // jumper housings
}
translate([0,0,-12.4-explode]) { color("orange") import("stl/dog-battery-tub-v1.stl"); color("gold") translate([-32.5,-18,1.6]) cube([65,36,10]); }
