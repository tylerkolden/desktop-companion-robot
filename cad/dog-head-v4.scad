// Dog head V4 (Puppy V2, 2026-12-08): the screen and the ears are now fastened from OUTSIDE.
// What was wrong with V3 (owner report + STL check 2026-12-08):
//  1. The keeper bar behind the screen could not be screwed in: its screws point at the face, so the
//     screwdriver has to come from the back of the head, which is a closed wall.
//  2. The ear screws (M2 x 10) barely reached the inserts: the head curves away from the flat ear,
//     so ear + gap + head wall + gap to the post was about 8.6mm: only ~1.4mm of thread in the insert.
//  3. The 2 inserts under the chin plate had 2.0mm deep holes for 3mm inserts.
// V4:
//  - part="face": the front of the head is now a separate FACE PLATE (window and nose on it).
//    The screen slides into the head from the front until it hits the back stops, then the face
//    plate goes on with 2 M2 x 6 screws (the two "cheek" dots) into M2 x 4 inserts pressed in from
//    the front. The screen can come out any time without taking the head off.
//  - part="shell": the head without its front; 9mm holes where the ear hubs pass through to the posts.
//  - part="chin": bosses under the 2 chin inserts so the holes are 3.4mm deep (M2 x 3 insert, M2 x 5 screw).
//  - Ears: use dog-ears-v3 (a hub reaches through the head wall and screws straight onto the chin post).
// Assembly: chin onto the body roof (2 M2 x 5 from inside), body cover on, head down over the chin,
// 2 ears (M2 x 10 each). Pull the 4 OLED wires out of the front, plug the screen, slide it in, face
// plate on with 2 M2 x 6.
// Shell: print open side DOWN with tree supports. Chin: flat, no supports. Face: back face down, no supports.
// ---- history: V3 notes below ----
// Dog head V3 (Puppy V2, 2026-12-02): fixes Head V2, which did not fit (owner report).
// What was wrong with V2:
//  1. The head is round, so its opening at the bottom is smaller than its middle. The chin plate and
//     OLED slot were drawn at the middle's size, so the head could never be lowered over them: the
//     opening reaches only x=65.5 at the front, the OLED slot stood out to x=72.7.
//  2. The OLED slot was drawn for 27.5 x 27.8; the owner's board (grid photos) is about 29.6 wide
//     (header edge) x 28.4 tall x 4.0 thick (PCB + glass), header pins out the back.
// V3:
//  - part="shell": the head cover now HOLDS THE SCREEN itself: a ledge, two side guides and a
//    screwed keeper bar behind it (screen pressed flat against the face window). 0.75mm wiggle each
//    side, 1.0mm gap where the head hugs the body cover.
//  - part="keeper": the bar behind the screen. 2 M2 x 6 into M2 x 4 inserts in the head.
//  - part="chin": the head mount. It is cut to the head's opening minus 1mm all round, so the head
//    drops over it. 2 M2 x 3 inserts underneath (M2 x 5 up through the body roof from inside, before
//    the body cover goes on) and an M2 x 4 insert in each ear post (ear screws M2 x 10).
// Assembly: chin onto the body roof. Head upside down in your hand: screen in, face down onto the
// window, header at the top, plug the 4 wires on, keeper bar on. Wires down through the chin, head
// down over the chin, 2 ear screws.
// Shell: print open side DOWN with tree supports. Chin and keeper: flat, no supports.
include <dog-puppy2-common.scad>
part="shell"; // [shell,chin,face]
$fn=56;
hx0=head_cx-head[0]/2; hx1=head_cx+head[0]/2;
in_front=hx1-wall;                        // inside of the face
skirt_clr=1.0;                            // head to body cover
// OLED, owner's grid photos 2026-12-02 (about +/-0.5): width along the header edge, height, PCB+glass
oled=[29.6,28.4,4.0]; wig=0.75;
oled_bot=70;                              // board bottom (on the ledge): clears the face's rounded bottom corners
win=[25,17]; win_z=oled_bot+oled[1]/2;    // window centred on the board, like V2
gw=2; ledge_h=2;                          // side guides and ledge
hold_d=oled[2]+0.3;                       // guides/ledge reach back past the board
boss_y=18.3; boss_r=2.75; boss_z=win_z;   // keeper bosses beside the board
kp=[2.5,5];                               // keeper bar: thickness (x), height (z)
mouth_step=0.5;
module interior() intersection() { head_solid(0); union() { head_solid(wall); shell_solid(-skirt_clr); } }
// the head's opening: what still fits through every level from the bottom edge to the chin top
module mouth() intersection_for(z=[head_bot:mouth_step:chin_top]) projection(cut=true) translate([0,0,-z]) interior();
module head_outer3() difference() { head_solid(0); shell_solid(-skirt_clr); }
face_t=wall;                                // face plate thickness: the old front wall
cut_x=hx1-face_t;                           // the head stops here, the face plate starts here
stop=[1.5,1.2];                             // back stops behind the screen: thickness (x), overlap onto the board edge
fboss_y=19.3; fboss_r=3.25; fboss_z=win_z; fboss_l=6.5;   // face plate bosses (cheeks), inserts from the front
module holder() intersection() {
  head_solid(wall/2);                     // merge into the wall, never poke out
  difference() {
    union() {
      translate([in_front-hold_d,-oled[0]/2-wig-gw,oled_bot-ledge_h]) cube([hold_d+1,oled[0]+2*wig+2*gw,ledge_h]);       // ledge
      for(sy=[-1,1]) translate([in_front-hold_d, sy>0 ? oled[0]/2+wig : -oled[0]/2-wig-gw, oled_bot-ledge_h]) cube([hold_d+1,gw,oled[1]*0.75+ledge_h]);  // side guides
      for(sy=[-1,1]) translate([in_front-hold_d-stop[0], sy>0 ? oled[0]/2-stop[1] : -oled[0]/2-wig-gw, oled_bot-ledge_h])
        cube([stop[0]+0.01,stop[1]+wig+gw,oled[1]*0.75+ledge_h]);                                                    // back stops behind the board's side edges
      for(sy=[-1,1]) hull() {             // face plate bosses
        translate([cut_x-fboss_l,sy*fboss_y,fboss_z]) rotate([0,90,0]) cylinder(r=fboss_r,h=fboss_l);
        translate([cut_x-fboss_l,sy*(oled[0]/2+wig+gw/2),fboss_z-fboss_r]) cube([fboss_l,0.01,2*fboss_r]);
      }
    }
    for(sy=[-1,1]) translate([cut_x-fboss_l-1,sy*fboss_y,fboss_z]) rotate([0,90,0]) cylinder(d=3.4,h=fboss_l+2);   // M2 x 4 insert, from the front
  }
}
ear_hole=9;                                 // ear hub 8 + 0.5 per side
module head_whole() {
  difference() {
    union() {
      difference() { head_outer3(); head_solid(wall); }
      difference() { translate([hx1-1,0,win_z-win[1]/2-5]) scale([0.55,1,0.75]) sphere(5); head_solid(wall); }   // nose
      holder();
    }
    translate([hx1-wall-1,-win[0]/2,win_z-win[1]/2]) cube([wall+3,win[0],win[1]]);       // screen window
    for(sy=[-1,1]) translate([ear_x,sy*(head[1]/2),ear_z]) rotate([90,0,0]) cylinder(d=ear_hole,h=16,center=true);
  }
}
module head_shell() difference() {
  head_whole();
  translate([cut_x,-50,0]) cube([50,100,200]);                                           // front comes off: the face plate
}
module face() difference() {                // in whole-dog coordinates (the assembly uses it as is)
  intersection() { head_whole(); translate([cut_x,-50,0]) cube([50,100,200]); }
  for(sy=[-1,1]) translate([cut_x-1,sy*fboss_y,fboss_z]) rotate([0,90,0]) cylinder(d=m2_free,h=face_t+3);   // M2 x 6 through the face
}
post=[8,5]; post_top=ear_z+5;
cboss_d=7; cboss_h=3.4;                     // V4: insert hole depth under the chin; the boss top keeps 1mm over it
module chin() {
  difference() {
    intersection() {
      translate([0,0,chin_z]) linear_extrude(post_top-chin_z) offset(delta=-1) mouth();      // 1mm inside the opening, all the way up
      head_solid(wall+1);                                                                    // and 1mm inside the head where it curls in at the top
      union() {
        translate([hx0-5,-head[1],chin_z]) cube([head[0]+10,2*head[1],chin_t]);
        for(p=chin_screw) translate([p[0],p[1],chin_z]) cylinder(d=cboss_d,h=cboss_h+1);   // V4: bosses over the chin inserts
        for(sy=[-1,1]) translate([ear_x-post[0]/2, sy>0 ? 0 : -40, chin_z]) cube([post[0],40,post_top-chin_z]);
      }
    }
    for(sy=[-1,1]) translate([ear_x-post[0]/2-1,-(16.5-post[1]),chin_top]) cube([post[0]+2,2*(16.5-post[1]),post_top]);   // posts only at the sides
    translate([wire_hole[0][0],-wire_hole[1],chin_z-1]) cube([wire_hole[0][1]-wire_hole[0][0],2*wire_hole[1],chin_t+2]);  // OLED wires down into the body
    for(p=chin_screw) translate([p[0],p[1],chin_z-1]) cylinder(d=3.4,h=1+cboss_h);       // M2 x 3 inserts from underneath, 3.4 deep (V3: 2.0)
    for(sy=[-1,1]) translate([ear_x,sy*30,ear_z]) rotate([90,0,0]) cylinder(d=3.4,h=2*(30-12.5),center=true);   // M2 x 4 inserts from outside; 30-12.5 keeps the middle solid
  }
}
if(part=="shell") head_shell(); else if(part=="chin") chin(); else if(part=="face") translate([0,0,-cut_x]) rotate([0,-90,0]) face();   // print pose: back face on the bed. On the dog: rotate([0,90,0]) translate([0,0,cut_x]) else assert(false,"part must be shell, chin or face");
// --- checks ---
function ear_in(z) = head[1]/2-head_R+sqrt(pow(head_R-wall,2)-pow(z-(head_top-head_R),2));  // inside of the head side at ear height
assert(oled_bot-wig>=face_z[0]+wall,"Screen above the face's bottom edge");
assert(oled_bot+oled[1]+wig<=face_z[1]-wall-2,"Screen below the face's top edge");
assert(win[0]<=oled[0]-3 && win[1]<=oled[1]-6,"Window smaller than the board, so it can't fall out the front");
assert(fboss_y-fboss_r>=oled[0]/2+wig-0.01,"Face bosses beside the screen, not in front of it");
assert(fboss_r-1.7>=1.5,"1.5mm+ of plastic around each face insert");
assert(fboss_y+2.0<=face_w/2-0.5,"M2 screw head (about 4 across) stays on the face plate");
assert(stop[1]<=1.5,"Back stops only touch the board edge");
assert(cboss_h+1<=chin_t+2 && 5-2<=cboss_h,"M2 x 5 from under the 2mm cover roof stays inside the 3.4mm chin hole");
assert(wire_hole[0][1]<=in_front-hold_d-3,"Wire hole behind the screen holder");
assert(chin_z>=shell_top,"Chin rests on the body roof");
echo(window_z=[win_z-win[1]/2,win_z+win[1]/2], screen_slot=[oled[0]+2*wig, "x", oled[1]+wig, "x", oled[2]], holder_x=[in_front-hold_d,in_front], ear_inner_y=ear_in(ear_z));
