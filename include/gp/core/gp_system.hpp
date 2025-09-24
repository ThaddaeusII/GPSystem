#pragma once

#include <gp/concepts/selector.hpp>
#include <gp/concepts/mutator.hpp>
#include <gp/concepts/crossover.hpp>
#include <gp/concepts/environment.hpp>
#include <gp/core/environment.hpp>
#include <gp/core/program.hpp>
#include <gp/core/gp_stats.hpp>
#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::core
{

template
<
    gp::concepts::Selector S,
    gp::concepts::Mutator M,
    gp::concepts::Crossover C,
    gp::concepts::Environment E
>
class GPSystem
{
public:
    GPSystem() = default;

    GPSystem(size_t pop_size,
            emp::Ptr<S> selector,
            emp::Ptr<M> mutator,
            emp::Ptr<C> crossover,
            emp::Ptr<E> environment)
      : selector(selector),
        mutator(mutator),
        crossover(crossover),
        environment(environment),
        initialPopulationSize(pop_size)
    {
        reset();
    }

    const GPStats& getStats() const noexcept
    {
        return curStats;
    }

    void reset()
    {
        population.clear();
        population.resize(initialPopulationSize);

        // TODO: initialize individuals properly
    }

    void evolve()
    {
        for (size_t gen = 0; gen < numberofGenerations; ++gen)
        {
            step();
        }
    }

    void step()
    {
        // TODO: selection, crossover, mutation

        evaluateFitness();
    }

    void evaluateFitness()
    {
        // TODO: fitness evaluation
    }

private:
    emp::vector<Program> population;
    emp::Ptr<S> selector;
    emp::Ptr<M> mutator;
    emp::Ptr<C> crossover;
    emp::Ptr<E> environment;

    GPStats curStats;

    size_t initialPopulationSize = 1;
    size_t numberofGenerations = 1;
    size_t maxInstructions = 1;
};

}
