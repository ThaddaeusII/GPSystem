#pragma once

#include <ranges>
#include <gp/utils/random_generator.hpp>
#include <gp/core/program.hpp>
#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::environments
{

class SymbolicRegression
{
public:
    SymbolicRegression()
    {
        // Test function
        func = [](double x) { return std::sin(x) + 2 * x - 3; };


        // Create N test cases in range [rStart, rEnd]
        const int nTests = 100;
        const int rStart = 0.0;
        const int rEnd = 1.0;
        double step = double(rEnd - rStart) / double(nTests - 1);

        tests.reserve(nTests);
        for (double x : std::views::iota(0, nTests))
            tests.push_back(x * step + rStart);

        // reset stack
        reset();
    }

    void evaluate(const emp::Ptr<gp::core::Program>& p)
    {
        auto& f = p->getFitness();
        f.clear();

        for (auto& t : tests)
        {
            reset();
            stack.push_back(t);
            p->execute();

            if (stack.empty())
                f.push_back(0.0);
            else
                f.push_back((std::abs(stack.back() - func(t)) < 0.001) ? 1.0 : 0.0);
        }
    }

    void reset()
    {
        // Clear stack
        stack.clear();
    }

    void setInstructions(emp::vector<std::function<void()>>& instr)
    {
        // Basic arithmatic
        instr.push_back([this]() { this->add(); });
        instr.push_back([this]() { this->subtract(); });
        instr.push_back([this]() { this->multiply(); });
        instr.push_back([this]() { this->divide(); });

        // Special functions
        instr.push_back([this]() { this->sin(); });
        instr.push_back([this]() { this->cos(); });
        instr.push_back([this]() { this->pow(); });
        instr.push_back([this]() { this->exp(); });
        instr.push_back([this]() { this->ln(); });
        instr.push_back([this]() { this->sqrt(); });
        instr.push_back([this]() { this->abs(); });

        // Constants
        for (auto & c : constants)
            instr.push_back([this, c]() { this->pushConstant(c); });
    }

    // --- INSTRUCTIONS ---

    // Adds top two values on stack, if possible, then leaves result on stack
    void add()
    {
        if (!verifyStackSize(2))
            return;

        double a = pop();
        double b = pop();

        stack.push_back(a + b);
    }

    // Adds top two values on stack, if possible, then leaves result on stack
    void subtract()
    {
        if (!verifyStackSize(2))
            return;

        double a = pop();
        double b = pop();

        stack.push_back(a - b);
    }

    // Adds top two values on stack, if possible, then leaves result on stack
    void multiply()
    {
        if (!verifyStackSize(2))
            return;

        double a = pop();
        double b = pop();

        stack.push_back(a * b);
    }

    // Adds top two values on stack, if possible, then leaves result on stack
    void divide()
    {
        if (!verifyStackSize(2))
            return;

        double a = pop();
        double b = pop();

        if (b == 0)
            return;

        stack.push_back(a / b);
    }

    // Performs sin with top of stack, if possible, then leaves result on stack
    void sin()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        stack.push_back(std::sin(a));
    }

    // Performs cos with top of stack, if possible, then leaves result on stack
    void cos()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        stack.push_back(std::cos(a));
    }
    
    // Performs exp with top two values of stack, if possible, then leaves result on stack
    void pow()
    {
        if (!verifyStackSize(2))
            return;

        double a = pop();
        double b = pop();

        stack.push_back(std::pow(a, b));
    }

    // Performs exp with top of stack, if possible, then leaves result on stack
    void exp()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        stack.push_back(std::exp(a));
    }

    // Performs log with top of stack, if possible, then leaves result on stack
    void ln()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        if (a <= 0)
            return;

        stack.push_back(std::log(a));
    }

    // Performs sqrt with top of stack, if possible, then leaves result on stack
    void sqrt()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        if (a < 0)
            return;

        stack.push_back(std::sqrt(a));
    }

    // Performs abs with top of stack, if possible, then leaves result on stack
    void abs()
    {
        if (!verifyStackSize(1))
            return;

        double a = pop();

        stack.push_back(std::abs(a));
    }

    void pushConstant(double c) { stack.push_back(c); }

private:
    double pop()
    {
        double b = stack.back();
        stack.pop_back();
        return b;
    }

    void push(double d) { stack.push_back(d); }

    bool verifyStackSize(size_t size) { return stack.size() >= size; }

    size_t numRegisters = 4;

    emp::vector<double> tests;
    emp::vector<double> stack;
    std::function<double(double x)> func;

    emp::vector<double> constants = {
        0.0, 1.0, 2.0, -1.0, -2.0,
        0.5, 0.25, 0.1, 0.01, -0.5, -0.25, -0.1, -0.01,
        3.141592653589793, 2.718281828459045
    };

};

}