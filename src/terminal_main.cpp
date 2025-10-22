#include <gp/core/gp_system.hpp>
#include <gp/core/program.hpp>
#include <gp/components/tournament_selection.hpp>
#include <gp/components/lexicase_selection.hpp>
#include <gp/components/uniform_mutator.hpp>
#include <gp/components/one_point_crossover.hpp>
#include <gp/environments/symbolic_regression.hpp>
#include <emp/base/Ptr.hpp>
#include <iostream>
#include <limits>
#include <string>

using namespace gp::core;
using namespace gp::components;
using namespace gp::utils;
using namespace gp::concepts;
using namespace gp::environments;

// --- Interactive terminal app ---
int main()
{
    std::cout << "=== Genetic Programming System (Terminal) ===\n";

    // Create GPSystem with default components
    emp::Ptr<LexicaseSelector> selector = emp::NewPtr<LexicaseSelector>();
    emp::Ptr<UniformMutator> mutator = emp::NewPtr<UniformMutator>();
    emp::Ptr<OnePointCrossover> crossover = emp::NewPtr<OnePointCrossover>();
    emp::Ptr<SymbolicRegression> environment = emp::NewPtr<SymbolicRegression>();

    GPSystem<TournamentSelector, UniformMutator, OnePointCrossover, SymbolicRegression>
        system(100, selector, mutator, crossover, environment);

    bool running = true;
    while (running) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Initialize population\n";
        std::cout << "2. Step (1 generation)\n";
        std::cout << "3. Evolve (all generations)\n";
        std::cout << "4. Show stats\n";
        std::cout << "5. Display program\n";
        std::cout << "6. Display population\n";
        std::cout << "10. Quit\n";
        std::cout << "Choice: ";

        int choice;
        std::cin >> choice;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        switch (choice) {
            case 1:
                system.reset();
                std::cout << "Population initialized.\n";
                break;
            case 2:
                system.step();
                std::cout << "One generation complete.\n";
                break;
            case 3:
                system.evolve(1000);
                std::cout << "Evolution complete.\n";
                break;
            case 4:
            {
                system.updateStats();
                const auto& stats = system.getStats();
                std::cout << "--- Stats ---\n";
                std::cout << "Avg fitness: " << stats.avg_fitness << "\n";
                std::cout << "Best fitness: " << stats.best_fitness << "\n";
                std::cout << "Best program index: " << stats.best_program << "\n";
                std::cout << "Avg program size: " << stats.avg_program_size << "\n";
                std::cout << "Min program size: " << stats.min_program_size << "\n";
                std::cout << "Max program size: " << stats.max_program_size << "\n";
                std::cout << "Current generation: " << system.getCurrentGeneration() << "\n";
                break;
            }
            case 5:
            {
                std::cout << "The population contains " << system.getpopulationSize() << " programs, which would you like to display?\n";
                std::cout << "Choice: ";
                int idx;
                std::cin >> idx;

                if (!std::cin) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input. Try again.\n";
                    continue;
                }

                auto& genome = system[idx]->getGenome();
                std::cout << "Program " << idx << ": ";
                for (auto& gene : genome)
                {
                    std::cout << gene->id << " ";
                }
                std::cout << "\n";
                break;
            }
            case 6:
            {
                for (size_t idx = 0; idx < system.getpopulationSize(); ++idx)
                {
                    auto& genome = system[idx]->getGenome();
                    std::cout << "Program " << idx << ": ";
                    for (auto& gene : genome)
                    {
                        std::cout << gene->id << " ";
                    }

                    std::cout << "   | ";
                    auto& fitness = system[idx]->getFitness();
                    for (auto& f : fitness)
                    {
                        std::cout << f << " ";
                    }

                    std::cout << "|\n";
                }
                break;
            }
            case 10:
                running = false;
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
                break;
        }
    }

    return 0;
}
