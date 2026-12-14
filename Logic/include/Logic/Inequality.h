#pragma once
#include "Logic/Comparator.h"
#include "Logic/Internal/Comparison.h"

namespace Angel::Logic
{

class Inequality : public Comparison<Inequality>
{
public:
    using Comparison<Inequality>::Comparison;
    constexpr static Order ope{L'≠'};
};

}
