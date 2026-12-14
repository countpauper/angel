#pragma once
#include "Logic/FoldOperation.h"

namespace Angel::Logic
{

FoldOperation Item(Expression lhs, Expression rhs);
FoldOperation Item(std::initializer_list<Expression> operands);

}
