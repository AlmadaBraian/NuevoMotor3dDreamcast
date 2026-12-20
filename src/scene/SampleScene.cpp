#include "SampleScene.h"

namespace en::sample {

Scene makeScene()
{
    const Uuid pedestal = "04eef68a-e24c-4692-83af-a7d903810914";
    return Scene("450d1b52-dd5b-4705-8a9a-d28d35774ec6", {
        {"6ea68cf9-ab2e-421a-8efc-42625da6fa8e", "Cubo", {}, cube,
         {{0, 0.75f, 0.15f}, {}, {1.5f, 1.5f, 1.5f}}},
        {"db9bfd78-f155-4569-9b38-727cfec3da82", "Esfera", {}, sphere,
         {{-2.65f, 0.85f, 0.3f}, {}, {1.7f, 1.7f, 1.7f}}},
        {pedestal, "Pedestal", {}, cylinder,
         {{1.85f, 0.7f, -1}, {}, {1.5f, 1.4f, 1.5f}}},
        {"9444637c-74f5-43fa-aba5-2ab08fab9cd4", "Cubo superior", pedestal, cube,
         {{0, 0.8f, 0}, {0, 20, 0}, {0.56f, 0.6f, 0.56f}}},
    });
}

} // namespace en::sample
