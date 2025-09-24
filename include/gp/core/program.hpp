#pragma once

#include <emp/base/vector.hpp>

namespace gp
{

class Program
{
public:
    Program() = default;

private:
    emp::vector<double> fitness;
};

}
