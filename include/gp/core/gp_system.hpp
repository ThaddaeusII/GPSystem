#pragma once

#include <gp/core/environment.hpp>
#include <gp/core/program.hpp>
#include <vector>

namespace gp
{

class GPSystem
{
public:
    GPSystem(size_t pop_size = 10) : population(pop_size) {}

    void reset();
    void step();
    int countPopulation() const;
    
private:
    Environment env;
    std::vector<Program> population;
};

}