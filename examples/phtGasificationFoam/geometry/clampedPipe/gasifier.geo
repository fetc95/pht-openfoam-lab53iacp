H=0.5;
L=0.1178511;
A1=.2*H;
A2=0.4*H;
A3=0.6*H;
A4=0.8*H;
B=0.4*L;
N=80;
h=H/N;
//+
Point(1) = {0, 0, 0, h*1.25};
//+
Point(2) = {L, 0, 0, h*0.3};
//+
Point(3) = {L, A1, 0, h*.75};
//+
Point(4) = {B, A2, 0, h*0.25};
//+
Point(5) = {B, A3, 0, h*0.25};
//+
Point(6) = {L, A4, 0, h*0.75};
//+
Point(7) = {L, H, 0, h*0.6};
//+
Point(8) = {0, H, 0, h*1.6};
//+
//Point(9) = {B, A1, 0, h};
//+
//Point(10) = {B, A4, 0, h};
//+
//Point(11) = {0, A1, 0, h};
//+
Point(12) = {0, A2, 0, h*0.8};
//+
Point(13) = {0, A3, 0, h*0.8};
//+
//Point(14) = {0, A4, 0, h};
//+
Point(15) = {B, 0, 0, h*1.25};
//+
Point(16) = {B, H, 0, h*1};
//+
Line(1) = {1, 15};
//+
Line(2) = {15, 2};
//+
Line(3) = {2, 3};
//+
Line(4) = {3, 4};
//+
Line(5) = {4, 5};
//+
Line(6) = {5, 6};
//+
Line(7) = {6, 7};
//+
Line(8) = {7, 16};
//+
Line(9) = {8, 16};
//+
Line(10) = {8, 13};//{8, 14};
//+
//Line(11) = {14, 13};
//+
Line(12) = {13, 12};
//+
Line(13) = {12, 1};//{12, 11};
//+
//Line(14) = {11, 1};
//+
//Line(15) = {15, 9};
//+
//Line(16) = {9, 3};
//+
//Line(17) = {11, 9};
//+
//Line(18) = {9, 4};
//+
Line(19) = {4, 12};
//+
Line(20) = {13, 5};
//+
//Line(21) = {5, 10};
//+
//Line(22) = {10, 6};
//+
//Line(23) = {14, 10};
//+
//Line(24) = {10, 16};
//+
Transfinite Curve {5} = 40 Using Bump 0.5;
Transfinite Curve {3} = 30 Using Bump 0.7;

Curve Loop(1) = {13, 1, 2, 3, 4, 19};
//+
Plane Surface(1) = {1};
//+
Curve Loop(2) = {19, -12, 20, -5};
//+
Plane Surface(2) = {2};
//+
Curve Loop(3) = {20, 6, 7, 8, -9, 10};
//+
Plane Surface(3) = {3};
//+
/*Curve Loop(4) = {18, -4, -16};
//+
Plane Surface(4) = {4};
//+
Curve Loop(5) = {19, -12, 20, -5};
//+
Plane Surface(5) = {5};
//+
Curve Loop(6) = {11, 20, 21, -23};
//+
Plane Surface(6) = {6};
//+
Curve Loop(7) = {21, 22, -6};
//+
Plane Surface(7) = {7};
//+
Curve Loop(8) = {10, 23, 24, -9};
//+
Plane Surface(8) = {8};
//+
Curve Loop(9) = {24, -8, -7, -22};
//+
Plane Surface(9) = {9};
*/
//+
Rotate {{0, 1, 0}, {0, 0, 0}, Pi/72} {
  Surface{1}; Surface{3}; Surface{2}; //Surface{2}; Surface{5}; Surface{6}; Surface{7}; Surface{8}; Surface{9}; 
}
//+
Extrude {{0, 1, 0}, {0, 0, 0}, -2*Pi/72} {
  Surface{1}; Surface{3}; Surface{2}; Layers{1}; Recombine; 
}
//+
/*Physical Surface("inlet", 188) = {35, 31};
//+
Physical Surface("outlet", 189) = {69, 72};
//+
Physical Surface("walls", 190) = {35, 39, 43, 61, 65};
//+
Physical Surface("wedgeS1", 191) = {1, 2, 3};
//+
Physical Surface("wedgeS2", 192) = {47, 91, 74};
//+
Physical Volume(193) = {1, 2, 3};*/
//+
Physical Surface("inlet") = {31, 35};
//+
Physical Surface("outlet") = {72, 69};
//+
Physical Surface("walls") = {65, 61, 90, 43, 39};
//+
Physical Surface("wedgeS1") = {1, 2, 3};
//+
Physical Surface("wedgeS2") = {74, 91, 47};
//+
Physical Volume(6) = {1, 3, 2};
