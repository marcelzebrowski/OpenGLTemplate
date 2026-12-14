#ifndef COLORS_HPP
#define COLORS_HPP

#include <glm/glm.hpp>

using Color = glm::vec3;

namespace Colors {
    inline constexpr Color Black    {0.0f, 0.0f, 0.0f};
    inline constexpr Color White    {1.0f, 1.0f, 1.0f};
    inline constexpr Color Red      {1.0f, 0.0f, 0.0f};
    inline constexpr Color Green    {0.0f, 1.0f, 0.0f};
    inline constexpr Color Blue     {0.0f, 0.0f, 1.0f};
    inline constexpr Color Yellow   {1.0f, 1.0f, 0.0f};
    inline constexpr Color Magenta  {1.0f, 0.0f, 1.0f};
    inline constexpr Color Cyan     {0.0f, 1.0f, 1.0f};
    inline constexpr Color Orange   {1.0f, 0.5f, 0.0f};
    inline constexpr Color Gray     {0.5f, 0.5f, 0.5f};
}

#endif