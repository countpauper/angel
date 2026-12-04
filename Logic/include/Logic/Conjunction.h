#pragma once
#include "Logic/GenericOperation.h"

namespace Angel::Logic
{

GenericOperation Conjunction(std::initializer_list<Expression> operands);
GenericOperation Conjunction(Tuple operands);

}
