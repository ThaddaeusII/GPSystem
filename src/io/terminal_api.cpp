#include <gp/io/terminal_api.hpp>

void gp::io::displayPopulation(const GPSystem &system)
{
    int p = system.countPopulation();
    std::cout << "Population size: " << p << std::endl;
}