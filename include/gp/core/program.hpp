#pragma once

#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>
#include <gp/core/instruction.hpp>

namespace gp::core
{

class Program
{
public:
    Program()
    {
    }

    ~Program()
    {
        /*for (auto &g : genome)
        {
            g.Delete();
        }*/
    }

    void execute()
    {
        for (auto& g : genome)
        {
            g->action();
        }
    }

    emp::vector<double>& getFitness() { return fitness; }
    emp::vector<emp::Ptr<gp::core::Instruction>>& getGenome() { return genome; }

private:
    emp::vector<double> fitness;
    emp::vector<emp::Ptr<gp::core::Instruction>> genome;
};

}
