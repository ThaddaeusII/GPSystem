#pragma once

#include <cstddef>
#include <gp/utils/random_generator.hpp>
#include <gp/core/program.hpp>

namespace gp::components
{

class RandomizeMutator
{
public:
    explicit RandomizeMutator(size_t size) : programSize(size) {}

    void mutate(emp::Ptr<gp::core::Program>& prog, emp::vector<std::function<void()>>& instrMap)
    {
        auto& rng = gp::utils::RandomGenerator::get();
        auto& genome = prog->getGenome();
        genome.resize(programSize);

        for (auto& gene : genome)
        {
            gene->id = rng.GetUInt(instrMap.size());
            gene->action = instrMap[gene->id];
        }
    }

private:
    size_t programSize = 10;
};

}