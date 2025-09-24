#pragma once

#include <emp/base/vector.hpp>

namespace gp::core
{

class Program
{
public:
    Program() = default;

    double getFitness() { return 0.0; }

private:
    emp::vector<double> fitness;
};

}
