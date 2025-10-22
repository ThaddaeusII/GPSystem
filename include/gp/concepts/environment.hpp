#pragma once

#include <concepts>
#include <gp/core/program.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::concepts
{

template <typename T>
concept Environment = requires(T t, emp::Ptr<gp::core::Program>& prog)
{
    { t.evaluate(prog) } -> std::same_as<void>;
    { t.reset() } -> std::same_as<void>;
};

}