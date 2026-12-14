#include "Logic/BinaryOperator.h"

namespace Angel::Logic
{

class CommutativeLeft : public BinaryOperator
{
public:
    using BinaryOperator::BinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};


class NonCommutativeRight : public BinaryOperator
{
public:
    using BinaryOperator::BinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};

class InvertSubsequentLeft : public BinaryOperator
{
public:
    using BinaryOperator::BinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};

class CommutativeOrdering : public BinaryOperator
{
public:
    using BinaryOperator::BinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};

class NonCommutativeOrdering : public BinaryOperator
{
public:
    using BinaryOperator::BinaryOperator;

protected:
    Tuple Fold(const Tuple& operands) const override;
};
}
