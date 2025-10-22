#pragma once

#include <concepts>
#include <gp/core/program.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::concepts
{

template <typename T>
concept Mutator = requires(T t, emp::Ptr<gp::core::Program>& prog, emp::vector<std::function<void()>>& instrMap)
{
    { t.mutate(prog, instrMap) } -> std::same_as<void>;
};

}