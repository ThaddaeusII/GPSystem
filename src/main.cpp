#include <gp/core/gp_system.hpp>
#include <gp/io/terminal_api.hpp>

int main()
{
    gp::GPSystem system(5);

    system.reset();
    system.step();

    gp::io::displayPopulation(system);

    return 0;
}
