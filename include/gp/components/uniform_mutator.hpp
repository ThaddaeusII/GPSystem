#pragma once

#include <cstddef>
#include <gp/utils/random_generator.hpp>
#include <gp/core/program.hpp>

namespace gp::components
{

class UniformMutator
{
public:
    explicit UniformMutator(double mutation_rate = 0.1, double insertion_rate = 0.1, double deletion_rate = 0.1, size_t max_genome_size = 20) 
        : mutate_rate(mutation_rate), insert_rate(insertion_rate), delete_rate(deletion_rate), max_size(max_genome_size) {}

    void mutate(emp::Ptr<gp::core::Program>& prog, emp::vector<std::function<void()>>& instrMap)
    {
        auto& rng = gp::utils::RandomGenerator::get();
        auto& genome = prog->getGenome();

        // Mutate genes
        for (auto& gene : genome)
        {
            if (rng.P(mutate_rate))
            {
                gene->id = rng.GetUInt(instrMap.size());
                gene->action = instrMap[gene->id];
            }
        }

        // Insert genes
        size_t current_size = genome.size();
        for (size_t i = 0; i < current_size && genome.size() < max_size; ++i)
        {
            if (rng.P(insert_rate))
            {
                auto new_gene = emp::NewPtr<gp::core::Instruction>();
                new_gene->id = rng.GetUInt(instrMap.size());
                new_gene->action = instrMap[new_gene->id];

                size_t pos = rng.GetUInt(genome.size() + 1);
                genome.insert(genome.begin() + pos, new_gene);
            }
        }

        // Delete genes
        for (size_t i = 0; i < genome.size(); )
        {
            if (rng.P(delete_rate) && genome.size() > 1)
            {
                genome.erase(genome.begin() + i);
            }
            else
            {
                ++i;
            }
        }
    }

private:
    double mutate_rate;
    double insert_rate;
    double delete_rate;
    size_t max_size;
};

}