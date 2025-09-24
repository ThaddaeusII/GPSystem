#include <gp/utils/random_generator.hpp>

emp::Random &gp::utils::RandomGenerator::get()
{
    thread_local emp::Random instance;
    return instance;
}
