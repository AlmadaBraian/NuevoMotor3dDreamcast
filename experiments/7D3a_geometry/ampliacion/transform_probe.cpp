#include "Scene.h"

#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using LMatrix = std::array<long double, 16>;
using DMatrix = std::array<double, 16>;
using P3 = std::array<long double, 3>;

template<class T> static std::array<T, 16> multiply(const std::array<T,16>& a, const std::array<T,16>& b) {
    std::array<T,16> out{};
    for (int i=0;i<4;++i) for (int j=0;j<4;++j) for (int k=0;k<4;++k)
        out[4*i+j] += a[4*i+k]*b[4*k+j];
    return out;
}

template<class T> static std::array<T,16> local(const en::Transform& t) {
    const T pi = std::acos(T(-1));
    const T radians = pi / T(180);
    const auto& s=t.scale; const auto& p=t.position;
    std::array<T,16> out{T(s[0]),0,0,0, 0,T(s[1]),0,0, 0,0,T(s[2]),0, 0,0,0,1};
    for (int axis=0;axis<3;++axis) {
        const T a=T(t.rotationDegrees[axis])*radians;
        const int i=(axis+1)%3, j=(axis+2)%3;
        std::array<T,16> r{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        r[4*i+i]=r[4*j+j]=std::cos(a);
        r[4*i+j]=-std::sin(a); r[4*j+i]=std::sin(a);
        out=multiply(r,out);
    }
    out[3]=T(p[0]); out[7]=T(p[1]); out[11]=T(p[2]);
    return out;
}

template<class T> static std::array<T,16> world(const std::vector<en::Transform>& chain) {
    auto result=local<T>(chain.back());
    for (size_t i=chain.size()-1;i>0;--i) result=multiply(local<T>(chain[i-1]),result);
    return result;
}

template<class T> static std::array<T,3> map(const std::array<T,16>& m, const std::array<T,3>& p) {
    std::array<T,3> out{};
    for(int i=0;i<3;++i) { out[i]=m[4*i+3]; for(int j=0;j<3;++j) out[i]+=m[4*i+j]*p[j]; }
    return out;
}

struct Sample { std::string id; std::vector<en::Transform> chain; std::array<double,3> point{}; };

static en::Transform make(float x=0,float y=0,float z=0,float rx=0,float ry=0,float rz=0,
                          float sx=1,float sy=1,float sz=1) {
    en::Transform t; t.position={x,y,z}; t.rotationDegrees={rx,ry,rz}; t.scale={sx,sy,sz}; return t;
}

int main() {
    const std::vector<Sample> samples{
        {"positive_1e8_child_quarter", {make(100000000.f), make(.25f)}, {0,0,0}},
        {"negative_1e8_child_quarter", {make(-100000000.f), make(.25f)}, {0,0,0}},
        {"positive_1e6_child_quarter", {make(1000000.f), make(.25f)}, {0,0,0}},
        {"positive_1e8_local_point_quarter", {make(100000000.f)}, {.25,0,0}},
        {"positive_1e8_rotated_child", {make(100000000.f), make(.25f,0,0,0,0,.0001f)}, {0,0,0}},
        {"three_level_scaled_rotated", {make(1000000.f,0,0,0,0,.1f,1.0001f,1,1),
                                         make(.25f,0,0,0,0,-.2f), make(.125f)}, {0,0,0}},
        {"cancellation_two_parents", {make(10000000.f), make(-10000000.f), make(.25f)}, {0,0,0}},
        {"large_then_cancel", {make(100000000.f), make(.25f), make(-100000000.f)}, {0,0,0}},
        {"negative_large_then_cancel", {make(-100000000.f), make(.25f), make(100000000.f)}, {0,0,0}}
    };
    std::cout << std::setprecision(20);
    for (const auto& s : samples) {
        std::vector<en::Entity> entities;
        for(size_t i=0;i<s.chain.size();++i) {
            en::Entity e; e.id="n"+std::to_string(i); e.parent=i ? "n"+std::to_string(i-1) : "";
            e.local=s.chain[i]; entities.push_back(e);
        }
        en::Scene scene("precision", std::move(entities));
        const auto pm=scene.worldMatrix("n"+std::to_string(s.chain.size()-1));
        en::Point point{s.point[0],s.point[1],s.point[2]}, actual{};
        for(int i=0;i<3;++i) { actual[i]=pm[4*i+3]; for(int j=0;j<3;++j) actual[i]+=pm[4*i+j]*point[j]; }
        const auto dm=world<double>(s.chain);
        const auto lm=world<long double>(s.chain);
        const auto dp=map(dm, std::array<double,3>{s.point[0],s.point[1],s.point[2]});
        const auto lp=map(lm, P3{s.point[0],s.point[1],s.point[2]});
        auto regional_chain=s.chain;
        regional_chain.front().position={0,0,0};
        const auto regional_matrix=world<double>(regional_chain);
        const auto rp=map(regional_matrix, std::array<double,3>{s.point[0],s.point[1],s.point[2]});
        std::cout << s.id;
        for(int i=0;i<3;++i) std::cout << ' ' << actual[i] << ' ' << dp[i] << ' ' << lp[i];
        for(int i=0;i<3;++i) std::cout << ' ' << rp[i];
        std::cout << '\n';
    }
}
