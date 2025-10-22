#pragma once

#include <concepts>
#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>
#include <gp/core/program.hpp>

namespace gp::concepts
{

template <typename T>
concept Selector = requires(T t, const emp::vector<emp::Ptr<gp::core::Program>>& pop)
{
    { t.selectParent(pop) } -> std::convertible_to<size_t>;
};

}