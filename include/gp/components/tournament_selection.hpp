#pragma once

#include <cstddef>
#include <cassert>
#include <gp/utils/random_generator.hpp>
#include <gp/utils/comparison.hpp>
#include <gp/core/program.hpp>

namespace gp::components
{

class TournamentSelector
{
public:
    explicit TournamentSelector(size_t t_size = 7) : tournamentSize(t_size)
    {
        assert(t_size > 0);
    }

    template <typename Pop>
    size_t selectParent(const Pop& pop) const 
    {
        assert(!pop.empty());

        // Get random generator, pick first index
        auto& rng = gp::utils::RandomGenerator::get();
        size_t bestIndex = rng.GetUInt(pop.size());

        // Check remaining indices in tournament size for better fitness, pick the maximum fitness found
        for (size_t i = 1; i < tournamentSize; ++i)
        {
            size_t idx = rng.GetUInt(pop.size());
            
            if (dominates(pop[idx], pop[bestIndex], rng)) bestIndex = idx;
        }

        return bestIndex;
    }

private:
    size_t tournamentSize = 0;

    bool dominates(const emp::Ptr<gp::core::Program>& a, const emp::Ptr<gp::core::Program>& b, emp::Random& rng) const
    {
        const auto& fa = a->getFitness();
        const auto& fb = b->getFitness();

        bool aDom = gp::utils::dominates(fa, fb);
        bool bDom = gp::utils::dominates(fb, fa);

        if (aDom && !bDom) return true;
        if (bDom && !aDom) return false;

        // Tie breaker
        return rng.P(0.5);
    }
};

}