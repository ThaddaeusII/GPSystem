#pragma once

#include <algorithm>
#include <gp/utils/random_generator.hpp>
#include <gp/concepts/selector.hpp>
#include <gp/concepts/mutator.hpp>
#include <gp/concepts/crossover.hpp>
#include <gp/concepts/environment.hpp>
#include <gp/components/tournament_selection.hpp>
#include <gp/components/uniform_mutator.hpp>
#include <gp/components/one_point_crossover.hpp>
#include <gp/core/environment.hpp>
#include <gp/core/program.hpp>
#include <gp/core/gp_stats.hpp>
#include <emp/base/vector.hpp>
#include <emp/base/Ptr.hpp>

namespace gp::core
{

template <gp::concepts::Selector S,
    gp::concepts::Mutator M,
    gp::concepts::Crossover C,
    gp::concepts::Environment E>
class GPSystem
{
public:
    GPSystem() = default;

    GPSystem(size_t popSize,
            emp::Ptr<S> selector,
            emp::Ptr<M> mutator,
            emp::Ptr<C> crossover,
            emp::Ptr<E> environment)
      : selector(selector),
        mutator(mutator),
        crossover(crossover),
        environment(environment),
        initialPopulationSize(popSize)
    {
        // Setup environment/instructions (MUST DO THIS FIRST, NEEDED FOR CREATING POPULATION)
        environment->setInstructions(instructionMap);

        // Initialize random population
        reset();

        // Evaluate initial generation
        evaluateFitness();
    }

    ~GPSystem()
    {
        /*
        selector.Delete();
        mutator.Delete();
        crossover.Delete();
        environment.Delete();

        for (auto &p : population)
        {
            p.Delete();
        }
        */
    }

    void updateStats()
    {
        
        double totalFitness = 0.0;
        double totalSize = 0;
        
        for (size_t i = 0; i < population.size(); ++i)
        {
            auto& p = population[i];

            // Sum test cases
            double f = 0.0;
            for (auto& t : p->getFitness())
                f += t;
            
            totalFitness += f;

            if (f > curStats.best_fitness)
            {
                curStats.best_fitness = f;
                curStats.best_program = i;
            }

            size_t pSize = p->getGenome().size();
            totalSize += pSize;
            curStats.max_program_size = (pSize > curStats.max_program_size) ? pSize : curStats.max_program_size;
            curStats.min_program_size = (pSize < curStats.min_program_size) ? pSize : curStats.min_program_size;
        }

        curStats.avg_fitness = totalFitness / population.size();
        curStats.avg_program_size = totalSize / population.size();
    }

    const GPStats& getStats() const noexcept {return curStats; }

    void reset()
    {
        // Reset generations
        currentGeneration = 0;
        
        // Delete old population
        for (size_t i = 0; i < population.size(); i++)
        {
            population[i].Delete();
        }

        // Randomly generate new population
        population.resize(initialPopulationSize);
        auto& rng = gp::utils::RandomGenerator::get();
        for (auto& prog : population)
        {
            prog = emp::NewPtr<gp::core::Program>();
            auto& genome = prog->getGenome();

            genome.resize(rng.GetUInt(maxInstructions) + 1);

            for (auto& gene : genome)
            {
                gene = emp::NewPtr<gp::core::Instruction>();
                gene->id = rng.GetUInt(instructionMap.size());
                gene->action = instructionMap[gene->id];
            }
        }

        // Initial generation fitness
        evaluateFitness();
    }

    void evolve(int n)
    {
        for (int i = 0; i < n; ++i)
        {
            step();
            currentGeneration++;
        }
    }

    void step()
    {
        // Next generation
        emp::vector<emp::Ptr<Program>> children;
        children.resize(population.size());

        // Select children
        for (auto &c : children)
        {
            size_t p1 = selector->selectParent(population);
            size_t p2 = selector->selectParent(population);

            c = crossover->cross(population[p1], population[p2]);
            mutator->mutate(c, instructionMap);
        }
        
        // Replace old generation with new
        std::swap(children, population);

        // Evaluate next generation
        evaluateFitness();

        // Delete pointers
        for (auto &c : children) c.Delete();
    }

    void evaluateFitness()
    {
        // Run all programs
        for (auto &p : population) environment->evaluate(p);
    }

    size_t getCurrentGeneration() const { return currentGeneration; }
    size_t getpopulationSize() const { return population.size(); }
    emp::Ptr<Program> operator[](size_t idx) { return population[idx]; }

private:
    emp::vector<emp::Ptr<Program>> population;
    emp::Ptr<S> selector;
    emp::Ptr<M> mutator;
    emp::Ptr<C> crossover;
    emp::Ptr<E> environment;

    emp::vector<std::function<void()>> instructionMap;

    GPStats curStats;

    size_t initialPopulationSize = 1000;
    size_t numberofGenerations = 1000;
    size_t currentGeneration = 0;
    size_t maxInstructions = 10;
};

}
