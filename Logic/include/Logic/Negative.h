#pragma once
#include "Logic/FoldOperation.h"
#include <iostream>

namespace Angel::Logic
{

FoldOperation Negative(Expression&& operand);
FoldOperation Negative(const Expression& operand);

}