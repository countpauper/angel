#pragma once
#include "Logic/FoldOperation.h"

namespace Angel::Logic
{

FoldOperation Equation(std::initializer_list<Expression> operands);
const FoldOperation* AsEquation(const Expression& e);

}
