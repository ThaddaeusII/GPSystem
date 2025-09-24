#pragma once

#include <emp/math/Random.hpp>

namespace gp::utils
{

class RandomGenerator
{
public:
    static emp::Random& get();

private:
    RandomGenerator() = default;
};

}