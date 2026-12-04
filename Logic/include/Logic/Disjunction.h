#pragma once
#include "Logic/FoldOperation.h"

namespace Angel::Logic
{

FoldOperation Disjunction(std::initializer_list<Expression> operands);

}
