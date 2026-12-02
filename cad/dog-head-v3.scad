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
part="shell"; // [shell,chin,keeper]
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
module holder() intersection() {
  head_solid(wall/2);                     // merge into the wall, never poke out
  difference() {
    union() {
      translate([in_front-hold_d,-oled[0]/2-wig-gw,oled_bot-ledge_h]) cube([hold_d+1,oled[0]+2*wig+2*gw,ledge_h]);       // ledge
      for(sy=[-1,1]) translate([in_front-hold_d, sy>0 ? oled[0]/2+wig : -oled[0]/2-wig-gw, oled_bot-ledge_h]) cube([hold_d+1,gw,oled[1]*0.75+ledge_h]);  // side guides
      for(sy=[-1,1]) hull() {             // keeper bosses
        translate([in_front-hold_d,sy*boss_y,boss_z]) rotate([0,90,0]) cylinder(r=boss_r,h=hold_d+1);
        translate([in_front-hold_d,sy*(oled[0]/2+wig+gw/2),boss_z-boss_r]) cube([hold_d+1,0.01,2*boss_r]);
      }
    }
    for(sy=[-1,1]) translate([in_front-hold_d-1,sy*boss_y,boss_z]) rotate([0,90,0]) cylinder(d=3.4,h=hold_d+0.5);   // M2 x 4 insert, from behind
  }
}
module head_shell() {
  difference() {
    union() {
      difference() { head_outer3(); head_solid(wall); }
      difference() { translate([hx1-1,0,win_z-win[1]/2-5]) scale([0.55,1,0.75]) sphere(5); head_solid(wall); }   // nose (V3: not inside, where the screen sits)
      holder();
    }
    translate([hx1-wall-1,-win[0]/2,win_z-win[1]/2]) cube([wall+3,win[0],win[1]]);       // screen window
    for(sy=[-1,1]) translate([ear_x,sy*(head[1]/2),ear_z]) rotate([90,0,0]) cylinder(d=m2_free,h=16,center=true);
  }
}
relief=[22,1.2];                          // keeper centre is thinner: clears the parts on the back of the board
module keeper() difference() {
  hull() for(sy=[-1,1]) translate([0,sy*boss_y,0]) cylinder(r=kp[1]/2,h=kp[0]);
  for(sy=[-1,1]) translate([0,sy*boss_y,-1]) cylinder(d=m2_free,h=kp[0]+2);
  translate([-kp[1],-relief[0]/2,kp[0]-relief[1]]) cube([2*kp[1],relief[0],relief[1]+1]);
}
post=[8,5]; post_top=ear_z+5;
module chin() {
  difference() {
    intersection() {
      translate([0,0,chin_z]) linear_extrude(post_top-chin_z) offset(delta=-1) mouth();      // 1mm inside the opening, all the way up
      head_solid(wall+1);                                                                    // and 1mm inside the head where it curls in at the top
      union() {
        translate([hx0-5,-head[1],chin_z]) cube([head[0]+10,2*head[1],chin_t]);
        for(sy=[-1,1]) translate([ear_x-post[0]/2, sy>0 ? 0 : -40, chin_z]) cube([post[0],40,post_top-chin_z]);
      }
    }
    for(sy=[-1,1]) translate([ear_x-post[0]/2-1,-(16.5-post[1]),chin_top]) cube([post[0]+2,2*(16.5-post[1]),post_top]);   // posts only at the sides
    translate([wire_hole[0][0],-wire_hole[1],chin_z-1]) cube([wire_hole[0][1]-wire_hole[0][0],2*wire_hole[1],chin_t+2]);  // OLED wires down into the body
    for(p=chin_screw) translate([p[0],p[1],chin_z-1]) cylinder(d=3.4,h=chin_t+0.01);       // M2 x 3 inserts from underneath
    for(sy=[-1,1]) translate([ear_x,sy*30,ear_z]) rotate([90,0,0]) cylinder(d=3.4,h=2*(30-12.5),center=true);   // M2 x 4 inserts from outside; 30-12.5 keeps the middle solid
  }
}
if(part=="shell") head_shell(); else if(part=="chin") chin(); else if(part=="keeper") keeper(); else assert(false,"part must be shell, chin or keeper");
// --- checks ---
function ear_in(z) = head[1]/2-head_R+sqrt(pow(head_R-wall,2)-pow(z-(head_top-head_R),2));  // inside of the head side at ear height
assert(oled_bot-wig>=face_z[0]+wall,"Screen above the face's bottom edge");
assert(oled_bot+oled[1]+wig<=face_z[1]-wall-2,"Screen below the face's top edge");
assert(win[0]<=oled[0]-3 && win[1]<=oled[1]-6,"Window smaller than the board, so it can't fall out the front");
assert(boss_y-boss_r>=oled[0]/2+wig-0.01,"Keeper bosses beside the screen, not in front of it");
assert(boss_y+kp[1]/2<=22.0-1,"Keeper bar 1mm+ inside the head sides (inside is 22.0 wide there, measured from the CAD)");
assert(wire_hole[0][1]<=in_front-hold_d-3,"Wire hole behind the screen holder");
assert(chin_z>=shell_top,"Chin rests on the body roof");
echo(window_z=[win_z-win[1]/2,win_z+win[1]/2], screen_slot=[oled[0]+2*wig, "x", oled[1]+wig, "x", oled[2]], holder_x=[in_front-hold_d,in_front], ear_inner_y=ear_in(ear_z));
