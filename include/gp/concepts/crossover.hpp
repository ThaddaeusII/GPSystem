#pragma once

#include <concepts>
#include <gp/core/program.hpp>

namespace gp::concepts
{

template <typename T>
concept Crossover = requires(T t, const gp::core::Program& prog1, const gp::core::Program& prog2)
{
    { t(prog1, prog2) } -> std::same_as<gp::core::Program>;
};

}