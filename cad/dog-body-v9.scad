// Dog body V9 (2026-12-08): Body V8 with the 2 tail servo holes back to 1.7mm self-threading pilots
// (M2 x 6 from the ear side, exactly like the leg servo screws). Full-dog check 2026-12-08: the 3.4mm
// insert holes left only 0.7mm of plastic between the insert and the servo opening, so melting the
// insert in would bulge into the opening or split it. The SG90's ear holes fix where the holes go, so
// the hole has to get smaller: a 1.7 pilot leaves 1.5mm. Everything else is unchanged from V8.
// Dog body V8 (2026-12-02): Body V7 with 0.75mm (was 0.5) between the frame and the body cover at the rounded corners, for wiggle room
// (1.0 would cut into the wall around the leg servo screws). The long sides already have 1.0.
// Dog body V7 (Puppy V2): everything screws into M2 brass heat-set inserts (owner's kit: M2 inserts
// 3.2 across, 2-6 long; M2 screws 5-10 long). Owner request 2026-12-02. Changes from V6:
//  - the 4 top-plate holes are plain 3.4mm holes, 7 deep, for an M2 x 4 insert (no nut slot). M2 x 8 down through the deck.
//  - the 2 tail servo holes are round 3.4mm holes for M2 x 4 inserts pressed in from the back (ear side). M2 x 6 through the ear.
//  - 4 insert holes through the floor (M2 x 3 inserts pressed in from underneath) for the belly battery tub,
//    and a wire hole in the floor for the battery lead.
// 3.4 printed holes come out about 3.1 on this printer: right for a 3.2 insert to melt into.
// Dog body V6 (Puppy V2): Body V5 with bigger holes (owner request 2026-12-02).
//  - the 4 deck (top plate) holes are now 3.4mm, like the sensor holes, with an M2 nut slot that
//    opens toward the middle of the body. M2 x 10 goes down through the deck into the nut. No more
//    self-threading pilots for the deck.
//  - the 2 tail servo holes are now 3.4mm too, with an M2 nut pocket on the front face of the tail
//    plate. The top pocket is open at the top so the nut drops in from above.
// Body V5 (Puppy V2): Body V4 with a stronger tail mount (closed box, no slot to the edge).
// Body V4: servos mount from the INSIDE (owner request 2026-11-28, black PETG).
// Each leg SG90 goes in from the middle of the body: its ears rest on the INNER face of the side
// wall and the case end + gear tower poke out through the same 23 x 12.9 opening as the V4 cradle.
// Changes from Body V3:
//  - walls 50 apart inside (was 40) so two servos facing each other have about 8-10mm between them
//  - no cable slot above each servo (the cable now stays inside the body)
//  - the oval screw slots are narrow pilot slots (1.7 wide, was 2.4): an M2 x 6 screw goes in from
//    the inside, through the servo ear, and cuts its own thread in the wall. No nuts.
//  - the plan is trimmed to follow the inside of the shell (the wider corners would hit it)
//  - deck posts moved to x=+/-4 (Deck V4 screws stay clear of the shell screw blocks)
//  - the tail plate (same as Body V3) also uses pilot slots, screws from behind, no nuts
// Print floor-down, no supports (the openings bridge 23mm). Units mm. OpenSCAD 2021.01.
include <dog-puppy2-common.scad>
$fn=48;
body_l=23; body_w=12.9;                 // servo opening, from the owner-confirmed V4 cradle
wall_t=body_wall_t; inner_w=body_inner_w;
slot_d=m2_pilot; slot_in=13.8; slot_out=15.4;   // ear screw slots, same positions as V4, narrow pilot
shaft_from_end=5.9; wall_h=deck_z; floor_t=3; body_len=120;
post_x=4; post_l=7; post_in=5; pilot_d=m2_pilot; pilot_depth=10;   // deck screws, M2 x 10
hole_d=3.4;                             // V6: same free hole as the sensor (owner request)
deck_hole_depth=7;                      // M2 x 8 = 3 deck + 5 into the post (M2 x 4 insert + 1 spare)
tub_pts=[for(sx=[-1,1],sy=[-1,1]) [sx*20, sy*22.0]];   // battery tub screw tabs (dog-battery-tub-v1.scad)
bat_wire=[[36,44],[-3,3]];              // floor hole for the battery lead, between the front servos
mpu=[21,16]; mpu_hole=15.5; mpu_hole_in=2.5; mpu_post_h=3; mpu_post_d=6; mpu_free=3.4; mpu_nut=4.0+0.6;
open_cx=shaft_x-(body_l/2-shaft_from_end);
fit=wall+0.75;                           // stay this far inside the shell's outer outline

module capsule(x1,x2,d,h) { hull() for(x=[x1,x2]) translate([x,0,0]) cylinder(d=d,h=h); }
module wall_cuts() for(sx=[-1,1]) {
  cx=sx*open_cx;
  translate([cx-body_l/2,-1,shaft_z-body_w/2]) cube([body_l,wall_t+2,body_w]);
  for(side=[-1,1]) translate([cx,-1,shaft_z]) rotate([-90,0,0]) capsule(side*slot_in,side*slot_out,slot_d,wall_t+2);
}
// one deck hole: a plain M2 insert hole down the post
module deck_hole() translate([0,0,wall_h-deck_hole_depth]) cylinder(d=hole_d,h=deck_hole_depth+1);
module mpu_holes() { for(sx=[-1,1]) translate([sx*mpu_hole/2, mpu[1]/2-mpu_hole_in, 0]) children(); }
module body() intersection() {
  difference() {
    union() {
      translate([-body_len/2,-(inner_w/2+wall_t),0]) cube([body_len,inner_w+2*wall_t,floor_t]);
      for(sy=[-1,1]) translate([-body_len/2, sy>0 ? inner_w/2 : -inner_w/2-wall_t, 0]) cube([body_len,wall_t,wall_h]);
      for(sx=[-1,1],sy=[-1,1]) translate([sx*post_x-post_l/2, sy>0 ? inner_w/2-post_in : -inner_w/2, 0]) cube([post_l,post_in+0.01,wall_h]);
      mpu_holes() translate([0,0,floor_t]) cylinder(d=mpu_post_d,h=mpu_post_h);
    }
    for(sy=[-1,1]) translate([0, sy>0 ? inner_w/2 : -inner_w/2-wall_t, 0]) wall_cuts();
    for(sx=[-1,1],sy=[-1,1]) translate([sx*post_x,sy*(inner_w/2+1),0]) mirror([0,sy<0?1:0,0]) deck_hole();
    for(p=tub_pts) translate([p[0],p[1],-1]) cylinder(d=hole_d,h=floor_t+2);
    translate([bat_wire[0][0],bat_wire[1][0],-1]) cube([bat_wire[0][1]-bat_wire[0][0],bat_wire[1][1]-bat_wire[1][0],floor_t+2]);
    mpu_holes() { translate([0,0,-1]) cylinder(d=mpu_free,h=floor_t+mpu_post_h+2); translate([0,0,-1]) cylinder(d=mpu_nut/cos(30),h=nut_h+1,$fn=6); }
  }
  translate([0,0,-1]) linear_extrude(wall_h+2) shell_plan(fit);
}

// --- tail mount (Body V5): a closed box instead of a lone plate ---
// Body V4's plate stood on a 3mm floor tongue only: its side ribs started 1mm past the plate edge and
// never touched it, and the cable slot cut the plate open to its edge. V5 makes a stiff U-shaped box:
// plate + two angled side webs into the side walls + a full floor, and the slot becomes a closed notch.
px0=tail_ear_x; px1=px0+tail_plate_t; plate_w=32; plate_z=[0,tail_zc+17.6];
web_t=4; web_z=wall_h;                              // webs run full wall height, deck rests on the walls ahead of them
tail_hole=13.9; tail_hole_d=m2_pilot;                                     // V7: SG90 ear hole about 13.9 from the case middle (drawing: 22.8 case, 4.7 ears)
notch=[6,4.5];                                      // closed notch beside the opening (+y): servo cable bump on the way in, then the 5V wires
web_end_x=-body_len/2+1;                            // webs end 1mm inside the side walls
module web(sy) hull() {
  translate([px0, sy>0 ? plate_w/2-web_t : -plate_w/2, 0]) cube([tail_plate_t,web_t,web_z]);
  translate([web_end_x-2, sy>0 ? inner_w/2-web_t+1 : -inner_w/2-1, 0]) cube([2,web_t,web_z]);
}
module tail_plate() difference() {
  union() {
    translate([px0,-plate_w/2,plate_z[0]]) cube([tail_plate_t,plate_w,plate_z[1]-plate_z[0]]);
    for(sy=[-1,1]) web(sy);
    hull() for(sy=[-1,1]) {                          // full floor between the webs
      translate([px0, sy>0 ? plate_w/2-web_t : -plate_w/2, 0]) cube([tail_plate_t,web_t,floor_t]);
      translate([web_end_x-2, sy>0 ? inner_w/2-web_t+1 : -inner_w/2-1, 0]) cube([2,web_t,floor_t]);
    }
  }
  translate([px0-1,-body_w/2,tail_zc-body_l/2]) cube([tail_plate_t+2,body_w,body_l]);                       // servo opening
  translate([px0-1,body_w/2-0.01,tail_zc-notch[0]/2]) cube([tail_plate_t+2,notch[1],notch[0]]);              // closed notch
  for(s=[-1,1]) translate([px0-1,0,tail_zc+s*tail_hole]) rotate([0,90,0]) cylinder(d=tail_hole_d,h=tail_plate_t+2);   // V9: M2 x 6 pilot holes
  translate([px1,-body_w/2-0.5,floor_t]) cube([web_end_x-px1,body_w+1,tail_zc+body_l/2+1]);                // room for the servo body
}
union() { body(); intersection() { tail_plate(); translate([0,0,-1]) linear_extrude(wall_h+10) shell_plan(fit); } }

// --- checks ---
servo_tip=case_top_y-22.7;              // inner end of each leg servo case (22.7 long)
assert(servo_tip>=4,"Facing servos have 8mm+ between them");
assert(inner_w/2+wall_t<=shell[1]/2-fit,"Walls inside the shell");
function in_shell(x,y,m) = let(cx=shell[0]/2-shell_rp, cy=shell[1]/2-shell_rp) sqrt(pow(max(0,abs(x)-cx),2)+pow(max(0,abs(y)-cy),2))<=shell_rp-m;
assert(in_shell(open_cx+slot_out+slot_d/2,inner_w/2+wall_t-0.3,fit),"Outer screw slots keep their full wall after trimming");
assert(in_shell(post_x+post_l/2,inner_w/2+wall_t,fit),"Deck posts keep their full wall");
assert(post_x+post_l/2<open_cx-body_l/2-5-1,"Deck posts clear of the servo ears (5mm past the case)");
assert(inner_w/2-post_in>mpu[1]/2+1,"MPU clear of the posts");
assert(inner_w/2+1-pilot_d/2-1>=inner_w/2-post_in && inner_w/2+1+pilot_d/2+1<=inner_w/2+wall_t,"Deck pilot has 1mm+ of plastic around it");
assert(tail_hole-tail_hole_d/2-body_l/2>=1.2,"Tail pilot hole keeps 1.2mm+ beside the servo opening");
assert(tail_zc+tail_hole+tail_hole_d/2<=plate_z[1]-1,"Top tail hole 1mm+ inside the plate");
assert(tail_zc-tail_hole-tail_hole_d/2>=floor_t-2.5,"Bottom tail hole near the floor but inside the plate");
for(p=tub_pts) assert(abs(p[1])+hole_d/2+1<=inner_w/2 && abs(abs(p[0])-post_x)>post_l/2+hole_d/2+1 && abs(p[0])+hole_d/2+1<open_cx-16.3,"Tub insert clear of walls, deck posts and servo ears");
for(p=tub_pts) assert(abs(abs(p[0])-mpu_hole/2)>5 || abs(abs(p[1])-(mpu[1]/2-mpu_hole_in))>5,"Tub insert clear of the sensor holes");
assert(bat_wire[1][1]<case_top_y-22.7,"Battery wire hole between the facing front servos");
assert(tail_zc+body_l/2<=deck_z-1,"Tail servo 1mm+ below the deck");
assert(plate_w/2-web_t>=body_w/2+notch[1]+1,"Webs start outside the notch");
assert(plate_w/2-web_t-(body_w/2+notch[1])>=1 && plate_w/2-(body_w/2+notch[1])>=5,"5mm+ of plate beside the notch (ring stays closed)");
assert(in_shell(px0,plate_w/2,fit),"Plate corners inside the shell");
assert(web_end_x<=-(open_cx+16.3)-1,"Webs end 1mm+ behind the rear leg servo ears (ears reach 16.3 from the opening centre)");
assert(tail_case_top_x+22.7<=-open_cx-body_l/2-0.8,"Tail servo clear of the rear leg servos");
assert(shell[1]/2+3<=leg_in_y,"Legs swing 3mm+ outside the shell");
echo(inner_w=inner_w, outer_w=inner_w+2*wall_t, servo_gap=2*servo_tip, gear_top=gear_top_y, leg_y=[leg_in_y,leg_out_y]);
