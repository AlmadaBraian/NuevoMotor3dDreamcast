#include "editor/EditorCamera.h"
#include "editor/Geometry.h"
#include "editor/Manipulator.h"
#include "scene/SampleScene.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
using namespace en;

void check(bool ok, const char* description)
{
    if (!ok)
        throw std::runtime_error(description);
}

bool near(float value, float expected)
{
    return std::abs(value - expected) < 0.0001f;
}

void picking()
{
    Geometry geometry;
    QMatrix4x4 ortho;
    ortho.ortho(-2, 2, -2, 2, -10, 10);
    const Entity ball{"ball", "", {}, sample::sphere, {{0,0,2}}};
    const Entity box{"box", "", {}, sample::cube, {{0,0,0}, {0,15,0}, {2,2,2}}};
    const Entity outside{"outside", "", {}, sample::cube, {{0,0,12}}};
    const Entity unsupported{"missing", "", {}, {"other","mesh"}, {{0,0,5}}};
    for (bool reversed : {false, true}) {
        Scene scene("depth", {reversed ? box : ball, reversed ? ball : box, outside, unsupported});
        check(geometry.pick(scene, ortho, {.05,.05}) == "ball", "Profundidad independiente del orden");
        check(geometry.pick(scene, ortho, {.22,.22}) == "box", "Hueco fuera de la silueta esférica");
        check(geometry.pick(scene, ortho, {.9,.9}).empty(), "Fondo sin seleccionar");
        // El centro de la caja está más lejos, pero la primera superficie es suya.
        scene.setTransform("box", {{0,0,0}, {}, {2,2,6}});
        check(geometry.pick(scene, ortho, {.05,.05}) == "box", "Profundidad de superficie");
    }

    QMatrix4x4 perspective;
    perspective.perspective(45, 1, .1f, 20);
    perspective.translate(0, 0, -6);
    Scene hierarchy("perspective", {
        {"base", "", {}, sample::cylinder, {{2,0,1}, {0,0,90}, {1,2,1}}},
        {"child", "", "base", sample::cube, {{0,1,1}, {0,35,0}, {.7f,1,1}}},
        box
    });
    check(geometry.pick(hierarchy, perspective, {.03,.01}) == "child", "Hijo en perspectiva");
    check(geometry.pick(hierarchy, perspective, {.96,.02}) == "base", "Cilindro girado");
}

void handles()
{
    const QSize size(800,600);
    const QPointF center(400,300);
    QMatrix4x4 vp;
    vp.ortho(-4,4,-3,3,-10,10);
    Scene scene("handles", {{"cube", "", {}, sample::cube, {}}});
    const QPointF starts[] = {{75,0}, {0,-75}, {-36,-36}};
    const QPointF offsets[] = {{47,0}, {0,-47}, {0,-47}};
    const QPointF arcs[] = {{0,-48}, {48,0}, {55,-55}};
    const QPointF ends[] = {{0,-70}, {70,0}, {-55,-55}};
    for (int i = 0; i < 3; ++i) {
        Manipulator move(scene, "cube", Tool::Move, vp, size);
        const auto start = center + starts[i];
        check(move.hit(start) == i, "Detección de flecha");
        move.begin(i, start);
        check(near(move.drag(start+offsets[i], 0).position[i], .47f), "Traslación sin ajuste");
        check(near(move.drag(start+offsets[i], .25f).position[i], .5f), "Ajuste por eje");
        check(near(move.drag(start-offsets[i], .2f).position[i], -.4f), "Ajuste negativo");
        check(move.drag(start, 1).position == Vec3{}, "Volver al inicio del gesto");

        Manipulator scale(scene, "cube", Tool::Scale, vp, size);
        check(scale.hit(start) == i, "Detección de escala");
        scale.begin(i, start);
        check(near(scale.drag(start+offsets[i], 1).scale[i], 1.5f), "Escala sin ajuste");
        check(near(scale.drag(start-3*offsets[i], 0).scale[i], .01f), "Escala mínima");

        Manipulator rotate(scene, "cube", Tool::Rotate, vp, size);
        check(rotate.hit(center+arcs[i]) == i, "Detección de aro");
        rotate.begin(i, center+arcs[i]);
        const auto value = rotate.drag(center+ends[i], 1);
        check(std::abs(value.rotationDegrees[i]) > 10, "Rotación por eje");
        check(value.rotationDegrees[(i+1)%3] == 0 && value.rotationDegrees[(i+2)%3] == 0,
              "Rotación sin alterar los otros campos");
        if (i == 2) {
            check(near(value.rotationDegrees[2], 90), "Signo de la rotación");
            rotate.drag(center + QPointF(-55,55), 0);
            check(near(rotate.drag(center + QPointF(55,55), 0).rotationDegrees[2], 270),
                  "Paso continuo por 180 grados");
        }
    }
}

void inherited()
{
    Scene scene("inherited", {
        {"parent", "", {}, sample::cylinder, {{.15f,0,0}, {0,0,90}, {3,2,1}}},
        {"child", "", "parent", sample::cube, {{0,0,0}, {0,0,90}}}
    });
    QMatrix4x4 vp;
    vp.ortho(-4,4,-3,3,-10,10);
    const auto parent = scene.worldMatrix("parent");
    Manipulator move(scene, "child", Tool::Move, vp, {800,600});
    move.begin(0, {475,300});
    const auto child = move.drag({537,300}, .25f);
    check(near(child.position[1], -.3f) && near(child.position[0], 0), "Inversa del padre");
    scene.setTransform("child", child);
    const auto world = scene.worldMatrix("child");
    check(near(world[3], .75f) && near(world[7], 0), "Ajuste mundial desde posición fuera de grilla");
    Manipulator scale(scene, "child", Tool::Scale, vp, {800,600});
    check(scale.hit({400,300}) == 0, "Eje de escala con dos giros heredados");
    scale.begin(0, {400,300});
    scene.setTransform("child", scale.drag({353,300}, 0));
    check(near(scene.worldMatrix("child")[0], -3) && parent == scene.worldMatrix("parent"),
          "Escala del hijo en su base local");

    scene.setTransform("parent", {});
    scene.setTransform("child", {{}, {0,20,0}});
    Manipulator overlap(scene, "child", Tool::Scale, vp, {800,600});
    check(overlap.hit({460,300}) == 0 && overlap.hit({364,264}) == 2,
          "Ejes locales superpuestos en frontal");
    scene.setTransform("child", {{}, {0,90,0}});
    Manipulator rings(scene, "child", Tool::Rotate, vp, {800,600});
    check(rings.hit({444,256}) == 0 && rings.hit({455,245}) == 2,
          "Aros seleccionables incluso en la singularidad Euler");
}

void views()
{
    auto scene = sample::makeScene();
    const auto& item = scene.entities().front();
    const QMatrix4x4 model(scene.worldMatrix(item.id).data());
    EditorCamera camera;
    camera.frame(model);
    const auto pivot = model.column(3).toVector3D();
    for (auto mode : {View::Front, View::Top, View::Side, View::Perspective}) {
        camera.setMode(mode);
        const bool perspective = mode == View::Perspective;
        const auto projection = camera.projection(4.f/3);
        check(projection.isAffine() != perspective, "Tipo de proyección");
        const auto view = camera.view();
        if (!perspective) {
            const int depth = mode == View::Top ? 1 : mode == View::Side ? 0 : 2;
            check(near(view(2,depth), 1), "Orientación ortográfica");
        }
        for (float steps : {8.f, -16.f, 8.f}) {
            camera.zoom(steps);
            const auto vp = camera.projection(4.f/3)*camera.view();
            Manipulator move(scene, item.id, Tool::Move, vp, {800,600});
            const QVector3D axis = mode == View::Side ? QVector3D(0,1,0) : QVector3D(1,0,0);
            const auto d = vp.map(pivot+axis*.1f)-vp.map(pivot);
            const QVector2D pixels(d.x()*400, -d.y()*300);
            const QPointF center(400,300);
            const QPointF tip = center + 94*pixels.normalized().toPointF();
            const int i = mode == View::Side ? 1 : 0;
            check(move.hit(tip) == i && move.hit(center+1.2*(tip-center)) < 0, "Longitud con zoom");
            move.begin(i, tip);
            check(near(move.drag(tip+pixels.toPointF(), 0).position[i], item.local.position[i]+.1f),
                  "Arrastre según la proyección de cámara");
        }
    }
}
} // namespace

int main()
try {
    picking();
    handles();
    inherited();
    views();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
