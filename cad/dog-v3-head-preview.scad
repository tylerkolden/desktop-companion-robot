// Picture for the 2026-12-02 fit fixes (not printed): body V8, deck V7, cover, head V3, tub V2. lift=head raised.
include <dog-puppy2-common.scad>
lift=30; cut=false;
module S(f) import(str("stl/",f,".stl"));
difference() { union() {
color("dimgray") S("dog-body-v8");
color("khaki") translate([0,0,deck_z]) S("dog-deck-v7");
color([0.94,0.76,0.48]) S("dog-shell-v3");
color("khaki") S("dog-head-v3-chin");
color("orange") translate([0,0,-12.6]) S("dog-battery-tub-v2");
translate([0,0,lift]) {
  color([0.94,0.76,0.48]) S("dog-head-v3-shell");
  color("navy") translate([69,-14.8,70]) cube([4,29.6,28.4]);
  color("black") translate([71.4,-13,73]) cube([1.7,26,22]);
  color("tomato") translate([66.2,0,84.2]) multmatrix([[0,0,1,0],[0,1,0,0],[-1,0,0,0],[0,0,0,1]]) S("dog-head-v3-keeper");
}
}
if(cut) translate([-200,0,-100]) cube([400,200,400]);
}
