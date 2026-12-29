#pragma once

#include <QMatrix4x4>
#include <QPointF>
#include <QList>

namespace en {

enum class View { Perspective, Top, Front, Side };

class EditorCamera {
public:
    QList<float> values() const {return {target_.x(),target_.y(),target_.z(),yaw_,pitch_,distance_};}
    void restore(const QList<float>& v){
        if(v.size()!=6 || !(v[5]>0))return;
        target_={v[0],v[1],v[2]};yaw_=v[3];pitch_=v[4];distance_=v[5];
    }
    void setFov(float v){fov=v;}
    void optics(float nearValue,float farValue,float span,float bank){
        nearClip=nearValue;farClip=farValue;vertical=span;roll=bank;
    }
    View mode() const { return mode_; }
    void setMode(View mode) { mode_ = mode; }
    QMatrix4x4 view() const;
    QMatrix4x4 projection(float aspect) const;
    void orbit(QPointF delta);
    void pan(QPointF delta, int height);
    void zoom(float steps);
    void frame(const QMatrix4x4& model);

private:
    friend class GameCamera;
    friend struct Playback;
    friend struct Guard;
    friend EditorCamera mixPose(EditorCamera,EditorCamera,const struct Blend&,double,float&);
    float fov=42,nearClip=0,farClip=0,vertical=0,roll=0;
    View mode_ = View::Perspective;
    QVector3D target_{0, 0.75f, 0};
    float yaw_ = 28;
    float pitch_ = 26;
    float distance_ = 9.5f;
};

} // namespace en
