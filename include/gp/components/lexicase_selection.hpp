#pragma once

#include <cstddef>
#include <algorithm>
#include <gp/utils/random_generator.hpp>
#include <gp/core/program.hpp>

namespace gp::components
{

class LexicaseSelector
{
public:
    explicit LexicaseSelector() {}

    template <typename Pop>
    size_t selectParent(const Pop& pop) const
    {
        assert(!pop.empty());

        auto& rng = gp::utils::RandomGenerator::get();
        emp::RandomStdAdaptor rngAdapter(rng);
        size_t pop_size = pop.size();

        // Get all indices of population
        emp::vector<size_t> candidates(pop_size);
        for (size_t i = 0; i < pop_size; ++i) candidates[i] = i;

        // Get random ordering of test cases (assumes all programs have same fitness size)
        size_t n_tests = pop[0]->getFitness().size();
        emp::vector<size_t> test_order(n_tests);
        for (size_t i = 0; i < n_tests; ++i) test_order[i] = i;
        std::shuffle(test_order.begin(), test_order.end(), rngAdapter);

        // Filter candidates sequentially by test case
        for (auto test_idx : test_order)
        {
            if (candidates.size() <= 1) break;

            // Find max fitness on this test
            double best = -std::numeric_limits<double>::infinity();
            for (auto c : candidates) best = std::max(best, pop[c]->getFitness()[test_idx]);

            // Keep only candidates with best fitness on this test
            emp::vector<size_t> survivors;
            for (auto c : candidates)
            {
                if (pop[c]->getFitness()[test_idx] == best) survivors.push_back(c);
            }

            candidates = std::move(survivors);
        }

        // Return one candidate at random if multiple remain
        return candidates[rng.GetUInt(candidates.size())];
    }
};

}
