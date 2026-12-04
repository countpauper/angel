#pragma once
#include "Logic/FoldOperation.h"

namespace Angel::Logic
{

FoldOperation Conjunction(std::initializer_list<Expression> operands);
FoldOperation Conjunction(Tuple operands);

}
