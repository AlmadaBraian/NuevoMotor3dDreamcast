#pragma once
#include "Figures.h"
#include <map>

namespace en::mapping {
using UV=std::array<double,2>;
enum class Mode { Original, Planar, Box, Cylinder, Sphere };
struct Projection {
    Mode mode=Mode::Original;
    int axis=1;
    bool world=false,stretch=false;
    Point origin{};
    UV size{1,1},repeat{1,1},offset{},pivot{};
    bool mirrorU=false,mirrorV=false;
    double degrees=0;
};
UV transform(UV,const Projection&);
using Chart=std::vector<std::vector<UV>>;
struct Source {
    Uuid id;
    std::string label,png;
    MeshRef catalog;
    Uuid part;
};
struct Texture {
    Uuid id;
    std::shared_ptr<const Source> image;
    int wrap=0;
    bool smooth=true,mips=true;
};
struct Surface {
    Uuid id;
    std::string name,color="#ffffff";
    std::shared_ptr<const Texture> texture;
    bool unlit=false,twoSided=false;
    int alpha=0;
    double opacity=1,threshold=.5,emission=0;
};
struct Application {
    std::shared_ptr<const Surface> material;
    Projection projection;
    Chart manual;
};
constexpr int Whole=-3,Caps=-2,Sides=-1;
struct Appearance {
    std::map<int,Application> slotsByTarget;
    std::vector<std::vector<size_t>> topology;
    const Application* resolve(int face,bool cap)const{
        for(int key:{face,cap?Caps:Sides,Whole}){
            auto it=slotsByTarget.find(key);
            if(it!=slotsByTarget.end())return &it->second;
        }
        return nullptr;
    }
};
void verify(const Appearance&,const figures::Geometry&);
void bind(Appearance&,const figures::Geometry&);
Chart project(const figures::Geometry&,const Projection&,const Matrix&);
}
