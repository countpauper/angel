#pragma once

#include "Logic/NewUnaryOperator.h"

namespace Angel::Logic
{

// A filter is a unary comparator operator that is used in matching
// For example =3 (not a kitty) matches $X if $X=3 
class Filter : public NewUnaryOperator
{
public:
    Filter(wchar_t c) : NewUnaryOperator(c, true) {}

    using NewUnaryOperator::NewUnaryOperator;
    Expression Matches(const Expression& lhs, const Expression& rhs, const Hypothesis& hypothesis) const override;
};

}

