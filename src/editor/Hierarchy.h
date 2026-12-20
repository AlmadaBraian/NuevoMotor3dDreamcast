#pragma once
#include "scene/Scene.h"
#include <unordered_set>

namespace en {
using Ids = std::unordered_set<Uuid>;
Ids subtree(const Scene& scene, const Uuid& root);
// Devuelve una escena validada o lanza invalid_argument sin modificar el original.
Scene reparent(const Scene& scene, const Uuid& root, const Uuid& parent);
}
