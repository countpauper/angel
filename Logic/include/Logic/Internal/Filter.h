#pragma once

#include "Logic/UnaryOperator.h"

namespace Angel::Logic
{

// A filter is a unary comparator operator that is used in matching
// For example =3 (not a kitty) matches $X if $X=3 
class Filter : public UnaryOperator
{
public:
    Filter(wchar_t c) : UnaryOperator(c, true) {}

    using UnaryOperator::UnaryOperator;
    Expression Matches(const Expression& lhs, const Expression& rhs, const Hypothesis& hypothesis) const override;
};

}

