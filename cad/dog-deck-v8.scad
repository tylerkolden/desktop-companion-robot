// Dog deck V8 (2026-12-31): Deck V7 with the 18650 battery, USB-C charger and 5V boost ON the deck, inside the body cover.
//  - battery holder along the right side (hooks click over its edges), PCA9685 moved 7.9mm to the left side
//  - all servo wires come up on the left side, through 3 slots; charger at the chest, boost on edge beside it
//  - 3 cover screws (2 left, 1 right) instead of 4; 2 holes for Switch bracket V1 at the front
// Do the 4 deck screws and the bracket first, then click in the holder, then screw on the PCA9685.
// Dog deck V7 (Puppy V2, 2026-12-02): Deck V6 switched to M2 heat-set inserts, with more wiggle room.
//  - 4 PCA posts: blind 3.4mm holes from the top for M2 x 4 inserts (no nut traps). PCA: 4 M2 x 6.
//  - 4 body-cover blocks: 3.4mm side holes for M2 x 4 inserts (were 1.7 self-tap pilots). Cover: 4 M2 x 6 (an M2 x 8 would bottom out).
//  - the outline is 1.0mm inside the body cover (was 0.7) and the blocks 0.8mm (was 0.5).
// Dog deck V6 (Puppy V2, 2026-12-02): Deck V5 plus
//  - 2 more servo wire slots, one per side at the front (same 10 x 6.5 size), so each leg servo has its own slot
//  - the red wiring block sits on a 1.5mm pad and is held by 2 M2 x 5 screws from underneath, up into its hollow pegs
// Deck V5 (Puppy V2): Deck V4 with the mini breadboard replaced by an ESP32 saddle (2026-12-02).
// The XIAO ESP32C3 snaps into the saddle at exactly the same spot (USB-C still lines up with the
// shell hole). It rests on two small blocks under its ends, between the two pin rows, so both pin
// rows hang free over a window in the deck. Female jumper wires push up onto any pin from below
// (3V3, GND, D4 = SDA, D5 = SCL to start) and run down into the body. No breadboard, no solder.
// Two flexible side walls with lips snap over the board's long edges; a back lip and two corner tabs
// at the USB end stop it sliding when the cable goes in or out.
// XIAO numbers (21 x 17.8, rows 15.24 apart, 7 pins at 2.54) from Seeed's drawing, not measured.
// Dog deck V4 (Puppy V2): Deck V3 moved to fit Dog body V4 (wider body, servos inside).
// Only the 4 deck screws moved: x=+/-4 (clear of the shell screw blocks) and y=+/-26 (the new wall).
// Screws on top of Dog body V4 with 4 M2 x 10 screws (they cut their own thread in the body posts).
// Rear: the PCA9685 (6-pin header pointing BACK, toward the tail).
// Front: the mini breadboard turned sideways, XIAO at the left end, USB-C out the left side.
// The MPU6050 stays on the body floor. Servo and MPU wires come up through the two rear slots.
// Four side blocks take the M2 screws that hold the body shell on.
// The outline follows the inside of the shell. Replaces deck V2 for Puppy V2.
// Print deck-down, no supports. Board sizes from the owner's grid photos (about +/-1mm).
include <dog-inside-power.scad>
$fn=40;
// PCA9685 way round: 6-pin header to the tail, servo plugs beside the battery, green power block to the left (clear of the cover screw blocks).
deck_x=[-62,72]; pca_y=7.9;
screw_x=4; screw_y=body_inner_w/2+1;     // matches post_x / pilots in dog-body-v4.scad
pca_ins=5+1; pca=[62.5,25.4]; pca_x0=-46; pca_hole=[57.2,19.8]; post_h=3; post_d=6.5; m2_hole=3.4;
header_plug=22;                         // 6-pin header (8) + Dupont plugs (14) behind the PCA
slots=[[-42,-30],[-28,-18.5],[18.5,25.5]]; slot_y=[21.2,25.0];   // servo wire slots, left side only
bb=[35,47]; rim_t=1.2; rim_h=2; bb_x0=18; // breadboard rim, open on the USB (+y) side
bb_w=bb[1]+2*clr+rim_t;
blk_x=[-13,13]; blk=[8,5.5,9];          // shell screw blocks (x centre, size), screw at blk_z
blk_z=deck_t+5; blk_y=shell[1]/2-wall-0.8-blk[1];
pcx=pca_x0+pca[0]/2;
// --- ESP32 (XIAO ESP32C3) saddle ---
xb=[17.8,21,1.2];                       // board: across the pins (x), along the pins (y), PCB thickness
x_cx=37.2; x_usb_y=24;                  // board centre x and USB end y: same as Deck V4 (shell USB hole x=37.2)
x_y0=x_usb_y-xb[1];
x_bot=14;                               // board underside above the deck bottom (Deck V4: breadboard 8.5 + header 2.5)
row=15.24/2; pitch=2.54; pins=7; hdr=2.54;  // pin rows +/-7.62 from the centre, header plastic 2.54 wide
pin_cy=x_y0+xb[1]/2;
house=2.6; house_l=14;                  // a Dupont female housing: 2.6 square, 14 long
sw_in=xb[0]/2+0.9; sw_t=1.6; lip=1.7; lip_t=1.0;   // side walls: 0.9 gap each side (room for the jumper housings), lips hook 0.8 over the board
rest_x=5; rest_l=2.8;                   // the two rest blocks: +/-5 across, 2.8 under each end of the board
win=[2*(row+house/2+0.6), pins*pitch+2];           // window under the pin rows
module saddle() translate([x_cx,0,0]) {
  for(e=[0,1]) {                                    // rest blocks under the board ends, between the rows
    y0 = e==0 ? x_y0-1.6 : x_usb_y-rest_l;
    translate([-rest_x,y0,deck_t-0.01]) cube([2*rest_x, rest_l+1.6, x_bot-deck_t+0.01]);
  }
  translate([-rest_x,x_y0-1.6,deck_t]) cube([2*rest_x,1.3,x_bot+xb[2]+1-deck_t]);      // back stop lip
  for(sx=[-1,1]) mirror([sx<0?1:0,0,0]) {
    translate([sw_in,x_y0+3,deck_t-0.01]) cube([sw_t,xb[1]-6,x_bot+xb[2]+0.3+lip_t-deck_t]);  // flexing side wall
    translate([sw_in,x_y0+3,x_bot+xb[2]+0.3]) hull() {                              // lip with a lead-in slope
      translate([-lip,0,0]) cube([lip+0.01,xb[1]-6,0.2]);
      translate([0,0,lip_t-0.01]) cube([0.01,xb[1]-6,0.01]);
    }
    translate([sw_in-1.2,x_usb_y+0.3,deck_t-0.01]) cube([1.2+sw_t,1.3,x_bot+xb[2]+1-deck_t]);  // USB-end corner tab
  }
}
// --- wiring block: the red 25-hole mini breadboard (owner's grid photos 2026-12-02, about +/-0.5mm) ---
// 22 long x 16.5 wide x 10.5 tall, two hollow pegs underneath (about 4.5 across, 2.9 tall, 11.2 apart,
// 2mm hole inside). Each row of 5 holes is joined inside, so 4 rows = 3V3, GND, SDA, SCL for the
// XIAO + 4 more boards. It sits in a low rim; the pegs drop into two holes in the deck.
rb=[22,16.5,10.5]; rb_peg=4.5; rb_peg_h=2.9; rb_pitch=11.2; rb_cx=35; rb_cy=-14; rim2=1.2; rim2_h=1.5;
pad_t=1.5; peg_pocket=rb_peg_h+0.3; rb_screw=2.4;   // V6: pad under the block, M2 x 5 up into each peg
peg_hole=rb_peg+2*clr; peg_slop=0.5;    // holes 0.5 longer each way: the peg spacing is from a photo
wslot=[[27,47],[-3.6,0]];               // wire slot between the block and the XIAO: XIAO wires come back up here
module rb_pad() translate([rb_cx-rb[0]/2-clr-rim2,rb_cy-rb[1]/2-clr-rim2,deck_t-0.01]) cube([rb[0]+2*clr+2*rim2,rb[1]+2*clr+2*rim2,pad_t+0.01]);
module rb_rim() translate([rb_cx,rb_cy,deck_t+pad_t-0.01]) difference() {
  translate([-rb[0]/2-clr-rim2,-rb[1]/2-clr-rim2,0]) cube([rb[0]+2*clr+2*rim2,rb[1]+2*clr+2*rim2,rim2_h]);
  translate([-rb[0]/2-clr,-rb[1]/2-clr,-1]) cube([rb[0]+2*clr,rb[1]+2*clr,rim2_h+2]);
  for(sx=[-1,1]) translate([sx*rb[0]/2-3,-1.5,-1]) cube([6,3,rim2_h+2]);   // finger notches at the ends
}
module rb_holes() for(sx=[-1,1]) translate([rb_cx+sx*rb_pitch/2,rb_cy,0]) {
  translate([0,0,deck_t+pad_t-peg_pocket]) hull() for(d=[-peg_slop,peg_slop]) translate([d,0,0]) cylinder(d=peg_hole,h=peg_pocket+1);   // peg pocket
  translate([0,0,-1]) hull() for(d=[-peg_slop,peg_slop]) translate([d,0,0]) cylinder(d=rb_screw,h=deck_t+pad_t);                // screw hole
}
module saddle_window() translate([x_cx-win[0]/2,pin_cy-win[1]/2,-1]) cube([win[0],win[1],deck_t+2]);
covers=[for(x=blk_l) [x,1], for(x=blk_r) [x,-1]];
// --- battery, charger, boost ---
module hook(x,l,side) translate([x,hold_c[1],deck_t]) mirror([0,side<0?1:0,0]) {      // clicks over the holder's 9.6 high side
  h=hold_pad+hold_side_h+0.3; y=hold[1]/2+0.5;
  translate([0,y,-0.01]) cube([l,1.2,h+1]);
  translate([0,y-0.95,h]) hull() { cube([l,1,0.2]); translate([0,0.94,0.99]) cube([l,0.01,0.01]); }
}
module power_adds() {
  intersection() {
    union() {
      for(x=[-45,-24,0]) translate([hold_c[0]+x+16.5-8+2,hold_c[1]-hold[1]/2,deck_t-0.01]) cube([16,hold[1],hold_pad+0.01]);
      for(x=[-56,5]) { hook(x,8,1); hook(x,8,-1); }
      for(s=[-1,1],dy=[-8.6,5.6]) translate([hold_c[0]+s*(hold[0]/2+0.5)+(s<0?-1.4:0),hold_c[1]+dy,deck_t-0.01]) cube([1.4,3,hold_pad+4]);
      // charger: two rails, snap walls, back stops
      for(y=[-chg[1]/2-0.5,chg[1]/2+0.5-2.2]) translate([53,chg_cy+y,deck_t-0.01]) cube([chg_x1-53,2.2,chg_z-deck_t+0.01]);
      for(m=[0,1]) translate([0,chg_cy,0]) mirror([0,m,0]) { translate([54,chg[1]/2+0.5,deck_t-0.01]) cube([11,1.2,chg_z+chg[2]+1.3-deck_t]);
        translate([54,chg[1]/2-0.4,chg_z+chg[2]+0.3]) hull() { cube([11,0.95,0.2]); translate([0,0.94,0.99]) cube([11,0.01,0.01]); } }
      for(y=[-4.8,0.8]) translate([chg_x1-chg[0]-0.4-1.6,chg_cy+y,deck_t-0.01]) cube([1.6,4,chg_z+chg[2]-deck_t]);
      // boost on edge: two walls, an end stop each side
      for(x=[bst[0]-1.2,bst[0]+boost[2]+0.9]) translate([x,bst[1],deck_t-0.01]) cube([1.2,16.3,9]);
      for(y=[bst[1]-1.2,bst[1]+16.3]) translate([bst[0]-1.2,y,deck_t-0.01]) cube([boost[2]+3.3,1.2,5]);
    }
    translate([0,0,-1]) linear_extrude(60) shell_plan(wall+1.0);
  }
}
module power_cuts() {
  translate([hold_c[0]-45,hold_c[1]-3,deck_t+hold_pad-0.6]) cube([90,6,2]);         // groove: the cell sits level with the holder base
  for(sx=[-1,1],sy=[-1,1]) { translate([hold_c[0]+sx*27.6,hold_c[1]+sy*8,-1]) cylinder(d=4.6,h=9); translate([hold_c[0]+sx*35.8,hold_c[1]+sy*8,-1]) cylinder(d=2.6,h=9); }
  for(sx=[-1,1]) translate([sx*screw_x,-screw_y,deck_t]) cylinder(d=5.6,h=6);       // deck screw heads under the holder
  for(sy=[-1,1]) translate([brk_scr[0],sy*brk_scr[1],-1]) cylinder(d=m2_free,h=deck_t+2);
  translate([20,hold_c[1]-4,deck_t]) cube([3.9,8,5]);                             // room for the front solder tab
  translate([51.5,-3,-1]) cube([5,6,deck_t+2]);                                     // switch wires come up here
  for(x=[bst[0]+1.6]) translate([x,bst[1]+3,-1]) cube([3,10,deck_t+2]);             // air under the boost
}
module deck() {
  difference() {
    union() {
      intersection() {
        translate([0,0,0]) linear_extrude(deck_t) shell_plan(wall+1.0);
        translate([deck_x[0],-50,-1]) cube([deck_x[1]-deck_x[0],100,10]);
      }
      for(sx=[-1,1],sy=[-1,1]) translate([pcx+sx*pca_hole[0]/2,pca_y+sy*pca_hole[1]/2,deck_t]) cylinder(d=post_d,h=post_h);
      saddle();
      rb_pad();
      rb_rim();
      power_adds();
      for(q=covers) translate([q[0]-blk[0]/2, q[1]>0 ? blk_y : -blk_y-blk[1], deck_t]) cube([blk[0],blk[1],blk[2]]);
    }
    for(sx=[-1,1],sy=[-1,1]) translate([pcx+sx*pca_hole[0]/2,pca_y+sy*pca_hole[1]/2,-1]) {
      translate([0,0,deck_t+post_h+1-pca_ins]) cylinder(d=3.4,h=pca_ins); }   // M2 x 4 insert from the top
    for(sx=[-1,1],sy=[-1,1]) translate([sx*screw_x,sy*screw_y,-1]) cylinder(d=m2_free,h=deck_t+2);
    for(q=slots) translate([q[0],slot_y[0],-1]) cube([q[1]-q[0],slot_y[1]-slot_y[0],deck_t+2]);
    power_cuts();
    saddle_window();
    rb_holes();
    translate([wslot[0][0],wslot[1][0],-1]) cube([wslot[0][1]-wslot[0][0],wslot[1][1]-wslot[1][0],deck_t+2]);
    for(q=covers) translate([q[0],q[1]*(blk_y+blk[1]/2+1),blk_z]) rotate([90,0,0]) cylinder(d=3.4,h=blk[1]+2-1.5,center=true);   // M2 x 4 inserts from outside; 0.75 solid at the inner face
  }
}
deck();
inner_w=body_inner_w;   // between the body walls
assert(pca_x0-header_plug>=-shell[0]/2+wall+5,"Room behind the PCA for its header plugs");
assert(pca_x0+pca[0]<=bb_x0-1,"PCA clear of the breadboard");
assert(x_cx-sw_in-sw_t>screw_x+3.5,"Saddle clear of the deck screw heads");
assert(rb_cy-rb[1]/2-clr-rim2>=-roof_in(0)*0+(-(shell[1]/2-wall-clr-0.2))+1,"Block rim inside the deck outline");
assert(deck_t+pad_t-peg_pocket>=1.2,"1.2mm+ of plastic under each peg for the screw head");
assert(roof_in(rb_cy-rb[1]/2)>=deck_top+pad_t+rb[2]+12,"12mm+ above the block for the jumper plugs");
assert(rest_x<=row-hdr/2-1.2 && rest_x<=row-house/2-1,"Rest blocks clear of the header plastic and the jumper housings");
assert(win[0]/2<=sw_in,"Window inside the side walls");
assert(x_bot-hdr-house_l>-6,"Jumper housings reach at most 6mm into the body");
assert(30+x_bot-hdr-house_l>=12.5+15-6.25+3,"Housings 3mm+ above the front leg servo");
assert(roof_in(x_usb_y)>=deck_top+x_bot-deck_t+xb[2]+4,"Board under the roof");
echo(xiao_x=[x_cx-xb[0]/2,x_cx+xb[0]/2], xiao_y=[x_y0,x_usb_y], board_bottom_z=deck_z+x_bot, housing_bottom_z=deck_z+x_bot-hdr-house_l);
assert(roof_in(pca_y+pca[1]/2)>=deck_top+post_h+1.6+20+1,"PCA servo plugs under the roof");
assert(pca_y-pca[1]/2-(hold_c[1]+hold[1]/2)>=1.6,"PCA beside the battery holder");
assert(slot_y[0]>=pca_y+pca[1]/2+0.5,"Wire slots beside the PCA");
