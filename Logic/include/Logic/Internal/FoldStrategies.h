#include "Logic/NewBinaryOperator.h"

namespace Angel::Logic
{

class CommutativeLeft : public NewBinaryOperator
{
public:
    using NewBinaryOperator::NewBinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};


class NonCommutativeRight : public NewBinaryOperator
{
public:
    using NewBinaryOperator::NewBinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};

class InvertSubsequentLeft : public NewBinaryOperator
{
public:
    using NewBinaryOperator::NewBinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};

class Ordering : public NewBinaryOperator
{
public:
    using NewBinaryOperator::NewBinaryOperator;

protected:
    bool commutative = false;
    Tuple Fold(const Tuple& operands) const override;
};
}
