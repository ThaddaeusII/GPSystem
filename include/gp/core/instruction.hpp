#pragma once

namespace gp::core
{

class Instruction
{
public:
    int id = -1;
    std::function<void()> action;

private:
    void execute() const
    {
        if (action) action();
    }
};

}