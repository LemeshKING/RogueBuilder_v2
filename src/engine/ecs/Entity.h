#ifndef ENTITY_H
#define ENTITY_H

#include <cstdint>
#include <functional>
#include <limits>

namespace RogueBuilder::ECS
{

class Registry;

class Entity
{
public:

    using Index = std::uint32_t;
    using Generation = std::uint32_t;

    static constexpr Index InvalidIndex = std::numeric_limits<Index>::max();

    constexpr Entity() noexcept = default;

    [[nodiscard]]
    constexpr Index index() const noexcept
    {
        return _index;
    }

    [[nodiscard]]
    constexpr Generation generation() const noexcept
    {
        return _generation;
    }

    [[nodiscard]]
    constexpr bool isNull() const noexcept
    {
        return _index == InvalidIndex;
    }

    constexpr explicit operator bool() const noexcept
    {
        return !isNull();
    }

    friend constexpr bool operator==(const Entity &lhs, const Entity &rhs) noexcept = default;

private:

    constexpr Entity(Index index, Generation generation) noexcept
        : _index(index), _generation(generation)
    {}

    friend class Registry;

    Index _index = InvalidIndex;
    Generation _generation = 0;
};

struct EntityHash
{
    [[nodiscard]]
    std::size_t operator()(const Entity &entity) const noexcept
    {
        const std::uint64_t value = (static_cast<std::uint64_t>(entity.generation()) << 32 | entity.index());

        return std::hash<std::uint64_t>{}(value);
    }
};
}



#endif // ENTITY_H
