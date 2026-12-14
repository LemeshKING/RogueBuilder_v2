#include "Registry.h"

#include <limits>
#include <stdexcept>

namespace RogueBuilder::ECS
{

Entity Registry::create()
{
    Entity::Index index = Entity::InvalidIndex;

    if(!_freeIndices.empty())
    {
        index = _freeIndices.back();
        _freeIndices.pop_back();

        EntityRecord &record = _entities[index];

        record.alive = true;
    }
    else
    {
        if(_entities.size() >= Entity::InvalidIndex)
            throw std::overflow_error("Entity index limit reached");

        index = static_cast<Entity::Index>(_entities.size());

        EntityRecord record;

        record.generation = 1;
        record.alive = true;

        _entities.push_back(record);
    }

    _aliveEntityCount++;

    return Entity(index, _entities[index].generation);

}

bool Registry::destroy(Entity entity)
{
    if(!isAlive(entity))
        return false;

    const Entity::Index index = entity.index();

    for(auto &storageEntry : _componentStorages)
        storageEntry.second->remove(index);

    EntityRecord &record = _entities[index];

    record.alive = false;

    _aliveEntityCount--;

    if(record.generation < std::numeric_limits<Entity::Generation>::max())
    {
        record.generation++;

        _freeIndices.push_back(index);
    }

    return true;
}

bool Registry::isAlive(Entity entity) const noexcept
{
    if(!entity)
        return false;

    const std::size_t index = static_cast<std::size_t>(entity.index());

    if(index >= _entities.size())
        return false;

    const EntityRecord &record = _entities[index];

    return record.alive && record.generation == entity.generation();
}

void Registry::clear()
{
    for(std::size_t i = 0; i < _entities.size(); i++)
    {
        const EntityRecord &record = _entities[i];

        if(!record.alive)
            continue;

        destroy(Entity(static_cast<Entity::Index>(i), record.generation));
    }

    for(auto &storageEntry : _componentStorages)
        storageEntry.second->clear();
}

void Registry::validateEntity(Entity entity) const
{
    if(!isAlive(entity))
        throw std::invalid_argument("Attempted to access an invalid or destroyed Entity");
}

}