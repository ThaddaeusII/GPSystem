#pragma once

#include <concepts>
#include <gp/core/program.hpp>

namespace gp::concepts
{

template <typename T>
concept Environment = requires(T t, gp::core::Program& prog)
{
    { t.evaluate(prog) } -> std::convertible_to<double>; 
};

}