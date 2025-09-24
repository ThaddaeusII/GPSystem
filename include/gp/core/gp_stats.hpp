#pragma once

#include <cstddef>

namespace gp::core
{

struct GPStats
{
    double avg_fitness = 0.0;
    double best_fitness = 0.0;
    size_t best_program = 0;
    double avg_program_size = 0.0;
    size_t min_program_size = 0;
    size_t max_program_size = 0;
};

}