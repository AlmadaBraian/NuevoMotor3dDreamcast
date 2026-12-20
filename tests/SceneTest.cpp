#include "scene/SampleScene.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool passed, const char* description)
{
    if (!passed)
        throw std::runtime_error(description);
}

bool rejected(const std::vector<en::Entity>& items)
{
    try {
        en::Scene scene("test", items);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

bool near(float actual, float expected)
{
    return std::abs(actual - expected) < 0.0001f;
}
} // namespace

int main()
try {
    auto scene = en::sample::makeScene();
    const auto& items = scene.entities();
    const auto& cube = items.at(0);
    const auto& child = items.at(3);
    check(scene.id() == en::sample::makeScene().id(), "Identidad de escena");
    check(cube.id != child.id && cube.mesh == child.mesh, "Instancias de una malla");
    check(!(cube.mesh == en::MeshRef{"otro", cube.mesh.resource}), "Ámbito de catálogo");
    check(rejected({cube, cube}), "UUID duplicado");
    check(rejected({child}), "Padre ausente");
    auto cyclic = scene.entity(child.parent);
    cyclic.parent = child.id;
    check(rejected({cyclic, child}), "Ciclo");

    const auto initial = scene.worldMatrix(child.id);
    scene.setTransform(cube.id, {{1, 2, 3}, {0, 90, 0}, {2, 3, 4}});
    check(initial == scene.worldMatrix(child.id), "Independencia de instancias");
    const auto m = scene.worldMatrix(cube.id);
    check(near(m[3], 1) && near(m[7], 2) && near(m[11], 3), "Posición en metros");
    check(near(m[8], -2) && near(m[5], 3) && near(m[2], 4), "Giro diestro y escala");

    scene.setTransform(child.id, {{0, 1, 0}});
    scene.setTransform(child.parent, {{2, 3, 4}, {0, 0, 90}, {1, 2, 1}});
    const auto inherited = scene.worldMatrix(child.id);
    check(near(inherited[3], 0) && near(inherited[7], 3) && near(inherited[11], 4),
          "Herencia de posición, giro y escala");
    check(near(child.local.position[1], 1), "El padre conserva la transformación local del hijo");
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
