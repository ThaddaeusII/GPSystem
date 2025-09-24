#pragma once

#include <concepts>
#include <vector>

namespace gp::operators
{

template<typename T, typename P>
concept SelectorConcept = requires(T s, P& population)
{
    { s.select(population) } -> std::same_as<std::vector<typename decltype(population)::value_type>>;
};

template<typename T, typename P>
concept MutatorConcept = requires(T m, P& program)
{
    { m.mutate(program) } -> std::same_as<void>;
};

template<typename T, typename P>
concept CrossoverConcept = requires(T c, P& p1, P& p2)
{
    { c.crossover(p1, p2) } -> std::same_as<void>;
};

}
