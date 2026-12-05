#pragma once
#include "Logic/FoldOperation.h"

namespace Angel::Logic
{

FoldOperation Exclusion(std::initializer_list<Expression> operands);
FoldOperation Exclusion(Tuple operands);

}
