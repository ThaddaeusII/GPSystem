#pragma once

#include <concepts>
#include <gp/core/program.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::concepts
{

template <typename T>
concept Crossover = requires(T t, emp::Ptr<gp::core::Program>& prog1, emp::Ptr<gp::core::Program>& prog2)
{
    { t.cross(prog1, prog2) } -> std::same_as<emp::Ptr<gp::core::Program>>;
};

}