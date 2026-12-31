include <dog-puppy2-common.scad>
$fn=56;
module interior() intersection() { head_solid(0); union() { head_solid(wall); shell_solid(-clr); } }
intersection_for(z=[58:0.5:69]) projection(cut=true) translate([0,0,-z]) interior();
