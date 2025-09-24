#include <gp/core/gp_system.hpp>
#include <gp/core/program.hpp>
#include <gp/concepts/selector.hpp>
#include <gp/concepts/mutator.hpp>
#include <gp/concepts/crossover.hpp>
#include <gp/concepts/environment.hpp>

#include <emp/base/Ptr.hpp>
#include <iostream>
#include <limits>
#include <string>

struct DummySelector
{
    template <typename Pop>
    size_t operator()(const Pop& pop)
    {
        return pop.size() > 0 ? 1 : 0;
    }
};

struct DummyMutator {
    void operator()(const gp::core::Program&)
    {
        // no-op
    }
};

struct DummyCrossover
{
    gp::core::Program operator()(const gp::core::Program&, const gp::core::Program&) { return gp::core::Program{}; }
};

struct DummyEnvironment
{
    double evaluate(const gp::core::Program&) { return 0.0; }
};

// --- Interactive terminal app ---
int main() {
    using namespace gp::core;

    std::cout << "=== Genetic Programming System (Terminal) ===\n";

    // Create GPSystem with dummy components for now
    emp::Ptr<DummySelector> selector = emp::NewPtr<DummySelector>();
    emp::Ptr<DummyMutator> mutator   = emp::NewPtr<DummyMutator>();
    emp::Ptr<DummyCrossover> crossover = emp::NewPtr<DummyCrossover>();
    emp::Ptr<DummyEnvironment> environment = emp::NewPtr<DummyEnvironment>();

    GPSystem<DummySelector, DummyMutator, DummyCrossover, DummyEnvironment> system(
        10, selector, mutator, crossover, environment
    );

    bool running = true;
    while (running) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Initialize population\n";
        std::cout << "2. Step (1 generation)\n";
        std::cout << "3. Evolve (all generations)\n";
        std::cout << "4. Show stats\n";
        std::cout << "5. Quit\n";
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
                system.evolve();
                std::cout << "Evolution complete.\n";
                break;
            case 4: {
                const auto& stats = system.getStats();
                std::cout << "--- Stats ---\n";
                std::cout << "Avg fitness: " << stats.avg_fitness << "\n";
                std::cout << "Best fitness: " << stats.best_fitness << "\n";
                std::cout << "Best program index: " << stats.best_program << "\n";
                std::cout << "Avg program size: " << stats.avg_program_size << "\n";
                std::cout << "Min program size: " << stats.min_program_size << "\n";
                std::cout << "Max program size: " << stats.max_program_size << "\n";
                break;
            }
            case 5:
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
