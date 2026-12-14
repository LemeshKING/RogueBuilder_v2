#ifndef REGISTRY_H
#define REGISTRY_H

#include "Entity.h"
#include "ComponentStorage.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace RogueBuilder::ECS
{

class Registry
{
public:
    Registry() = default;

    ~Registry() = default;

    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;

    Registry(Registry&&) = delete;
    Registry& operator=(Registry&&) = delete;

    Entity create();

    bool destroy(Entity entity);

    [[nodiscard]]
    bool isAlive(Entity entity) const noexcept;

    void clear();

    [[nodiscard]]
    std::size_t entityCount() const noexcept
    {
        return _aliveEntityCount;
    }

    template<typename T, typename... Args>
    T& emplace(Entity entity, Args&&... args)
    {
        validateEntity(entity);

        return assureStorage<T>().emplace(entity.index(), std::forward<Args>(args)...);
    }

    template<typename T>
    bool has(Entity entity) const noexcept
    {
        if(!isAlive(entity))
            return false;

        const auto *storage = findStorage<T>();

        return storage && storage->contains(entity.index());
    }

    template<typename T>
    T& get(Entity entity)
    {
        validateEntity(entity);

        auto *storage = findStorage<T>();

        if(!storage)
            throw std::out_of_range("Component storage does not exist");

        return storage->get(entity.index());
    }

    template<typename T>
    const T& get(Entity entity) const
    {
        validateEntity(entity);

        const auto *storage = findStorage<T>();

        if(!storage)
            throw std::out_of_range("Component storage does not exist");

        return storage->get(entity.index());
    }

    template<typename T>
    T* tryGet(Entity entity) noexcept
    {
        if(!isAlive(entity))
            return nullptr;

        auto *storage = findStorage<T>();

        if(!storage || !storage->contains(entity.index()))
            return nullptr;

        return &storage->get(entity.index());
    }

    template<typename T>
    const T* tryGet(Entity entity) const noexcept
    {
        if(!isAlive(entity))
            return nullptr;

        auto *storage = findStorage<T>();

        if(!storage || !storage->contains(entity.index()))
            return nullptr;

        return &storage->get(entity.index());
    }

    template<typename T>
    bool remove(Entity entity)
    {
        if(!isAlive(entity))
            return false;

        auto *storage = findStorage<T>();

        if(!storage)
            return false;

        return storage->remove(entity.index());
    }

    template<typename T>
    std::size_t componentCount() const noexcept
    {
        const auto *storage = findStorage<T>();

        return storage ? storage->size() : 0;
    }

private:
    struct EntityRecord
    {
        Entity::Generation generation = 1;

        bool alive = false;
    };

    template<typename T>
    ComponentStorage<T>& assureStorage()
    {
        static_assert(std::is_move_constructible_v<T> && std::is_move_assignable_v<T>, "Component must be movable");

        const std::type_index type(typeid(T));

        auto it = _componentStorages.find(type);

        if(it == _componentStorages.end())
        {
            auto storage = std::make_unique<ComponentStorage<T>>();

            auto *storagePtr = storage.get();

            _componentStorages.emplace(type, std::move(storage));

            return *storagePtr;
        }

        return *static_cast<ComponentStorage<T>*>(it->second.get());
    }

    template<typename T>
    ComponentStorage<T>* findStorage() noexcept
    {
        const std::type_index type(typeid(T));

        const auto it = _componentStorages.find(type);

        if(it == _componentStorages.end())
            return nullptr;

        return static_cast<ComponentStorage<T>*>(it->second.get());
    }

    template<typename T>
    const ComponentStorage<T>* findStorage() const noexcept
    {
        const std::type_index type(typeid(T));

        const auto it = _componentStorages.find(type);

        if(it == _componentStorages.end())
            return nullptr;

        return static_cast<ComponentStorage<T>*>(it->second.get());
    }

    void validateEntity(Entity entity) const;

    std::vector<EntityRecord> _entities;
    std::vector<Entity::Index> _freeIndices;

    std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> _componentStorages;

    std::size_t _aliveEntityCount = 0;
};

}
#endif // REGISTRY_H
