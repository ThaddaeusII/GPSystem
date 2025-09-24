#pragma once

#include <concepts>

namespace gp::instructions
{

template<typename T>
concept InstructionConcept = requires(T inst)
{
    { inst.executeStep() } -> std::same_as<bool>;
};

}