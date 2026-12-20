#pragma once

#include "Scene.h"

namespace en::sample {

// Identidades constantes para las primitivas de prueba en memoria.
inline const Uuid catalog = "850392bb-fb82-44dc-8f26-f8e2cd89fdbc";
inline const MeshRef cube{catalog, "8f5cd1bb-92f3-43ab-9733-2fb80ad66bb6"};
inline const MeshRef sphere{catalog, "24be4259-d3b0-44b6-9fdc-fc066cd5f608"};
inline const MeshRef cylinder{catalog, "77b54541-08ed-419d-8c00-c71e0e416636"};

inline const MeshRef plane{catalog, "848d3e55-f4d3-401a-83a4-402aa0049fc2"};

Scene makeScene();

} // namespace en::sample
