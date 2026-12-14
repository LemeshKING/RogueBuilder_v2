#ifndef COMPONENTSTORAGE_H
#define COMPONENTSTORAGE_H

#include "Entity.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace RogueBuilder::ECS
{

class IComponentStorage
{
public:

    virtual ~IComponentStorage() = default;

    virtual bool remove(Entity::Index entityIndex) = 0;

    virtual void clear() = 0;

    [[nodiscard]]
    virtual std::size_t size() const noexcept = 0;
};

template<typename T>
class ComponentStorage : public IComponentStorage
{
public:
    static_assert(std::is_move_assignable_v<T>, "Component must be move constructible");

    static_assert(std::is_move_assignable_v<T>, "Component must be move assignable");

    using ComponentType = T;

    static constexpr std::size_t InvalidDenseIndex = std::numeric_limits<std::size_t>::max();

    template<typename... Args>
    T& emplace(Entity::Index entityIndex, Args&&... args)
    {
        if(contains(entityIndex))
            throw std::logic_error("Entity already has this component");

        const std::size_t sparseIndex = static_cast<std::size_t>(entityIndex);

        if(sparseIndex >= _sparse.size())
            _sparse.resize(sparseIndex + 1, InvalidDenseIndex);

        const std::size_t denseIndex = _components.size();

        _entities.push_back(entityIndex);

        try
        {
            _components.emplace_back(std::forward<Args>(args)...);
        }
        catch (...)
        {
            _entities.pop_back();
            throw;
        }

        _sparse[sparseIndex] = denseIndex;

        return _components.back();
    }

    [[nodiscard]]
    bool contains(Entity::Index entityIndex) const noexcept
    {
        const std::size_t sparseIndex = static_cast<std::size_t>(entityIndex);

        if(sparseIndex >= _sparse.size())
            return false;

        const std::size_t denseIndex = _sparse[sparseIndex];

        if(denseIndex == InvalidDenseIndex)
            return false;

        return denseIndex < _entities.size() && _entities[denseIndex] == entityIndex;
    }

    T& get(Entity::Index entityIndex)
    {
        const std::size_t denseIndex = findDenseIndex(entityIndex);

        if(denseIndex == InvalidDenseIndex)
            throw std::out_of_range("Component not found");

        return _components[denseIndex];
    }

    const T& get(Entity::Index entityIndex) const
    {
        const std::size_t denseIndex = findDenseIndex(entityIndex);

        if(denseIndex == InvalidDenseIndex)
            throw std::out_of_range("Component not found");

        return _components[denseIndex];
    }

    bool remove(Entity::Index entityIndex) override
    {
        const std::size_t denseIndex = findDenseIndex(entityIndex);

        if(denseIndex == InvalidDenseIndex)
            return false;

        const std::size_t lastIndex = _components.size() - 1;

        if(denseIndex != lastIndex)
        {
            const Entity::Index movedEntity = _entities[lastIndex];

            _entities[denseIndex] = movedEntity;

            _components[denseIndex] = movedEntity;

            _components[denseIndex] = std::move(_components[lastIndex]);

            _sparse[static_cast<std::size_t>(movedEntity)] = denseIndex;
        }

        _entities.pop_back();
        _components.pop_back();
        _sparse[static_cast<std::size_t>(entityIndex)] = InvalidDenseIndex;

        return true;
    }

    [[nodiscard]]
    std::size_t size() const noexcept override
    {
        return _components.size();
    }

    [[nodiscard]]
    bool empty() const noexcept
    {
        return _components.empty();
    }

    [[nodiscard]]
    Entity::Index entityAt(std::size_t index) const
    {
        return _entities.at(index);
    }

    T& componentAt(std::size_t index)
    {
        return _components.at(index);
    }

    const T& componentAt(std::size_t index) const
    {
        return _components.at(index);
    }

    void clear() override
    {
        _entities.clear();
        _components.clear();
        _sparse.clear();
    }

private:

    [[nodiscard]]
    std::size_t findDenseIndex(Entity::Index entityIndex) const noexcept
    {
        const std::size_t sparseIndex =
            static_cast<std::size_t>(entityIndex);

        if (sparseIndex >= _sparse.size())
            return InvalidDenseIndex;

        const std::size_t denseIndex =
            _sparse[sparseIndex];

        if (denseIndex == InvalidDenseIndex)
            return InvalidDenseIndex;

        if (denseIndex >= _entities.size())
            return InvalidDenseIndex;

        if (_entities[denseIndex] != entityIndex)
            return InvalidDenseIndex;

        return denseIndex;
    }


    std::vector<Entity::Index> _entities;

    std::vector<T> _components;

    std::vector<std::size_t> _sparse;
};

}

#endif // COMPONENTSTORAGE_H
