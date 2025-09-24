#pragma once

#include <concepts>
#include <gp/core/program.hpp>

namespace gp::concepts
{

template <typename T>
concept Mutator = requires(T t, const gp::core::Program& prog)
{
    { t(prog) } -> std::same_as<void>;
};

}