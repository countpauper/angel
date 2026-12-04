#pragma once
#include "Logic/FoldOperation.h"
#include <iostream>

namespace Angel::Logic
{

FoldOperation Negation(Expression&& operand);
FoldOperation Negation(const Expression& operand);

}