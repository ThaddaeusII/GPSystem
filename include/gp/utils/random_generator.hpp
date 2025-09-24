#pragma once

#include <emp/math/Random.hpp>

namespace gp::utils
{

class RandomGenerator
{
public:
    static emp::Random& get()
    {
        thread_local emp::Random instance;
        return instance;
    }

private:
    RandomGenerator() = default;
};

}