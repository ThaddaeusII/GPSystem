#pragma once

#include <algorithm>
#include <gp/utils/random_generator.hpp>
#include <gp/core/program.hpp>
#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::components
{

class OnePointCrossover
{
public:
    emp::Ptr<gp::core::Program> cross(emp::Ptr<gp::core::Program>& parent1, emp::Ptr<gp::core::Program>& parent2) const
    {
        auto& rng = gp::utils::RandomGenerator::get();

        size_t len1 = parent1->getGenome().size();
        size_t len2 = parent2->getGenome().size();
        if (len1 == 0 || len2 == 0) return emp::Ptr<gp::core::Program>();

        // Pick a split point for parent1 (0..len1)
        size_t split = rng.GetUInt(len1 + 1);

        // Left from parent1, right from parent2
        auto child = emp::NewPtr<gp::core::Program>();
        auto& childGenome = child->getGenome();
        childGenome.reserve(split + (len2 > split ? len2 - split : 0));

        // Copy left segment (from parent1)
        childGenome.insert(childGenome.end(), parent1->getGenome().begin(), parent1->getGenome().begin() + split);

        // Copy right segment (from parent2)
        size_t right_len = len2 > split ? len2 - split : 0;
        if (right_len > 0)
        {
            childGenome.insert(childGenome.end(), parent2->getGenome().end() - right_len, parent2->getGenome().end());
        }

        return child;
    }
};

}
