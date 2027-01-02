#include "scene/Figures.h"
#include <map>
#include <iostream>
#include <stdexcept>
#include <algorithm>
using namespace en::figures;

void expect(bool ok){
    if(!ok) throw std::runtime_error("Unexpected geometry");
}
void closed(const Geometry& g){
    std::map<std::pair<size_t,size_t>,int> edges;
    for(auto& f:g.faces){
        auto a=f.loop.back();
        for(auto b:f.loop){
            expect(a!=b && b<g.vertices.size());
            expect(++edges[{a,b}]==1);
            a=b;
        }
    }
    for(auto [edge,n]:edges) expect(edges.count({edge.second,edge.first})==1 && n==1);
}
template<class F> void rejects(F f){
    try { f(); } catch(const std::exception&){return;}
    expect(false);
}
int main()try{
    Definition d;
    expect(topFace(d).size()==4);
    d.kind=Kind::Extruded;
    expect(topFace(d).front()[1]==1);
    d.extrusion.endCap=false;
    rejects([&]{topFace(d);});
    d.extrusion.growth=Growth::Reverse;
    expect(topFace(d).front()[1]==0);
    Definition box;
    box.kind=Kind::Extruded;
    auto mesh=editableGeometry(box);
    Change c;
    c.op=Operation::Extrude;c.face=1;c.value=1;
    auto taller=modified(mesh,c);
    expect(taller.faces.size()==10&&taller.vertices.size()==12);
    expect(taller.faces[1].uv==mesh.faces[1].uv);
    closed(taller);
    c.op=Operation::Move;c.points=mesh.faces[1].loop;c.delta={0,1,0};
    c.delta={0,-2,0};rejects([&]{modified(mesh,c);});
    c.delta={0,1,0};
    auto movedTop=modified(mesh,c);
    expect(movedTop.vertices[4][1]==2&&mesh.vertices[4][1]==1);
    c.points={0};c.delta={.1,.1,.1};
    rejects([&]{modified(mesh,c);});
    c.points={0,1};c.op=Operation::Split;
    auto splitEdge=modified(mesh,c);
    expect(splitEdge.vertices.size()==9);
    c.op=Operation::Merge;c.points={0,8};
    closed(modified(splitEdge,c));
    c.op=Operation::RemoveFace;c.face=1;c.points.clear();
    expect(modified(mesh,c).faces.size()==5);
    auto bad=mesh;bad.faces[0].loop[0]=9999;
    rejects([&]{validateMesh(bad);});
    bad=mesh;bad.faces[0].uv.clear();
    rejects([&]{validateMesh(bad);});
    bad=mesh;bad.faces.push_back(bad.faces[0]);
    rejects([&]{validateMesh(bad);});
    Profile p;
    p.outline={{0,0,0},{2,0,0},{1,0,1},{2,0,2},{0,0,2}};
    for(auto shape:{Shape::Rectangle,Shape::Square,Shape::Triangle,Shape::Circle,
        Shape::Ellipse,Shape::Regular,Shape::Free,Shape::Trapezoid,Shape::Semicircle}){
        p.shape=shape;
        auto before=profile(p);
        if(shape==Shape::Free) p.outline[1][0]+=1;
        else p.width+=1;
        expect(profile(p)!=before);
        Extrusion e;
        closed(extrude(p,e));
        e.direction={1,2,3};
        e.growth=Growth::Centered;
        e.endScale=.5;
        auto g=extrude(p,e);
        closed(g);
        expect(g.vertices.front()[1]==-g.vertices.back()[1]);
        e.growth=Growth::Reverse;
        e.endScale=0;
        closed(extrude(p,e));
        e.startCap=false;
        expect(extrude(p,e).faces.size()==before.size());
        e.direction={1,0,1};
        rejects([&]{extrude(p,e);});
    }
    for(bool half:{true,false}) closed(ellipsoid({1,2,3},16,8,half));
    p.shape=Shape::Free;
    p.outline={{0,0,0},{2,0,0},{2,0,2},{0,0,2}};
    auto split=edit(p,Edit::InsertAfter,3);
    expect(split.outline.size()==5);
    expect(edit(split,Edit::Remove,4).outline==p.outline);
    expect(edit(p,Edit::MergeNext,3).outline.size()==3);
    auto moved=edit(p,Edit::MoveEdge,3,{-1,0,0});
    expect(moved.outline[0][0]==-1 && moved.outline[3][0]==-1);
    auto bent=edit(p,Edit::MoveVertex,1,{0,0,.25});
    expect(edit(bent,Edit::AlignZ,0).outline==p.outline);
    rejects([&]{edit(p,Edit::MoveVertex,0,{2,0,0});});
    rejects([&]{edit(p,Edit::Remove,4);});
    p.outline={{0,0,0},{1,0,1},{1,0,0},{0,0,1}};
    rejects([&]{profile(p);});
    p.shape=Shape::Circle;
    p.segments=2;
    rejects([&]{profile(p);});
    rejects([]{ellipsoid({1,0,2},16,4,false);});
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}
