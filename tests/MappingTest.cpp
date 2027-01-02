#include "scene/UVTools.h"
#include <cmath>
#include <stdexcept>
using namespace en;
using namespace en::mapping;
static void check(bool ok){if(!ok)throw std::runtime_error("UV");}
int main(){
    figures::Geometry wall{{{0,0,0},{6,0,0},{6,3,0},{0,3,0}},{{figures::Region::Side,{0,1,2,3},{}}}};
    Matrix model{1,0,0,6,0,1,0,0,0,0,1,0,0,0,0,1};
    Projection p;p.mode=Mode::Box;
    auto a=project(wall,p,model);
    check(a[0][2]==UV{6,3});
    p.mode=Mode::Planar;p.axis=2;p.world=true;
    check(project(wall,p,model)[0][0]==a[0][1]);
    p.stretch=true;check(project(wall,p,model)[0][2]==UV{1,1});
    p.mirrorU=true;p.degrees=90;p.pivot={1,1};p.offset={2,1};p.repeat={2,3};
    auto uv=transform({2,1},p);
    check(std::abs(uv[0]-3)<1e-12&&std::abs(uv[1])<1e-12);
    p={};wall.faces[0].uv={{.25,.3},{1,0},{1,1},{0,1}};
    check(project(wall,p,model)[0]==wall.faces[0].uv);
    for(auto m:{Mode::Sphere,Mode::Cylinder}){
        p.mode=m;auto row=project(wall,p,model)[0];
        check(row[2][0]==.5&&row[2][1]>0);
    }
    figures::Geometry quad{{{0,0,0},{1,0,0},{1,1,0},{0,1,0}},
        {{figures::Region::Side,{0,1,2},{}},{figures::Region::Side,{0,2,3},{}}}};
    Chart uv0{{{0,0},{1,0},{1,1}},{{0,0},{1,1},{0,1}}};
    Corners edge{{0,0},{0,2}},all{{0,0},{0,1},{0,2},{1,0},{1,1},{1,2}};
    auto cut=editUV(quad,uv0,edge,OperationUV::Cut,256,256);
    check(cut[0]!=uv0[0]&&cut[1]==uv0[1]);
    check(editUV(quad,cut,edge,OperationUV::Stitch)==uv0);
    check(editUV(quad,uv0,all,OperationUV::Density,256,256,64)[0][1][0]==.25);
    auto flat=editUV(quad,uv0,all,OperationUV::Unfold);
    check(flat[1][0][0]>1);
    for(auto op:{OperationUV::Pack,OperationUV::Atlas}){
        auto packed=editUV(quad,cut,all,op,512,512);
        for(auto& row:packed)for(auto point:row)for(double x:point)check(x>0&&x<1);
    }
    bool refused=false;
    try{editUV(quad,uv0,{},OperationUV::Separate);}catch(const std::invalid_argument&){refused=true;}
    check(refused);
}
