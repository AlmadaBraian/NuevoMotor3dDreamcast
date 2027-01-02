#include "Scene.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace en {
namespace {

Matrix multiply(const Matrix& a, const Matrix& b)
{
    Matrix result{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k)
                result[4*i + j] += a[4*i + k] * b[4*k + j];
    return result;
}

Matrix localMatrix(const Transform& t)
{
    // Convención provisional (P-03). Sistema diestro, metros, Y arriba.
    constexpr float radians = 3.14159265f / 180;
    const auto& p = t.position;
    const auto& s = t.scale;
    Matrix result{s[0],0,0,0, 0,s[1],0,0, 0,0,s[2],0, 0,0,0,1};
    for (int axis = 0; axis < 3; ++axis) {
        const float angle = t.rotationDegrees[axis] * radians;
        const int i = (axis + 1) % 3;
        const int j = (axis + 2) % 3;
        Matrix rotation{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        // The spatial evaluator uses exact quarter turns. Keep editor edges
        // coincident at those angles, without snapping nearby rotations.
        const auto degrees=std::remainder(t.rotationDegrees[axis],360.f);
        const bool cardinal=std::remainder(degrees,90.f)==0;
        const float cosine=cardinal?(degrees==0?1.f:std::abs(degrees)==180?-1.f:0.f):std::cos(angle);
        const float sine=cardinal?(degrees==90?1.f:degrees==-90?-1.f:0.f):std::sin(angle);
        rotation[4*i + i] = rotation[4*j + j] = cosine;
        rotation[4*i + j] = -sine;
        rotation[4*j + i] = sine;
        result = multiply(rotation, result);
    }
    result[3] = p[0];
    result[7] = p[1];
    result[11] = p[2];
    return result;
}

Matrix withInstance(Matrix world,const ImportedHierarchyInstance& instance)
{
    return instance.id.empty() ? world : multiply(world, localMatrix(instance.offset));
}
} // namespace

Matrix rootModelMatrix(const Entity& item)
{
    if(!item.parent.empty())throw std::invalid_argument("Se requiere una entidad raíz");
    return withInstance(localMatrix(item.local),item.instance);
}

Scene::Scene(Uuid id, std::vector<Entity> entities)
    : id_(std::move(id)), entities_(std::move(entities))
{
    if (id_.empty())
        throw std::invalid_argument("Escena sin identificador");
    for (std::size_t i = 0; i < entities_.size(); ++i) {
        refreshPosition(entities_[i].local);
        const auto& item = entities_[i];
        if (!item.parent.empty() && !index_.count(item.parent))
            throw std::invalid_argument("El padre debe existir antes que el hijo");
        if (item.id.empty() || !index_.emplace(item.id, i).second)
            throw std::invalid_argument("Identificador de entidad vacío o duplicado");
    }
}

const Entity& Scene::entity(const Uuid& id) const
{
    return entities_[index_.at(id)];
}

void Scene::setTransform(const Uuid& id, const Transform& local)
{
    auto next=local;
    refreshPosition(next);
    entities_[index_.at(id)].local = std::move(next);
}

Matrix Scene::modelMatrix(const Uuid& id) const
{
    return withInstance(worldMatrix(id),entity(id).instance);
}

Matrix Scene::worldMatrix(const Uuid& id) const
{
    const auto* item = &entity(id);
    Matrix result = localMatrix(item->local);
    while (!item->parent.empty()) {
        item = &entity(item->parent);
        result = multiply(localMatrix(item->local), result);
    }
    return result;
}

} // namespace en
