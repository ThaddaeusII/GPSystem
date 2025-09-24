#pragma once

#include <concepts>
#include <emp/base/vector.hpp>
#include <gp/core/program.hpp>

namespace gp::concepts
{

template <typename T>
concept Selector = requires(T t, const emp::vector<gp::core::Program>& pop)
{
    { t(pop) } -> std::convertible_to<size_t>;
};

}