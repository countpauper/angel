#include "Logic/NewBinaryOperator.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{


NewBinaryOperator::NewBinaryOperator(wchar_t code, bool multiary, bool comparator) 
    : NewOperator(code, multiary?3:2, false, comparator) 
{
}

NewBinaryOperator::~NewBinaryOperator() = default;

Tuple NewBinaryOperator::operator()(const Tuple& operands) const
{
    if (operands.size()==1)
    {
        if (unary)
            return (*unary)(operands);
        else 
            return operands;
    }

    return Fold(operands);
}

unsigned NewBinaryOperator::MinimumOperands() const 
{ 
    if (identity)
        return 0;
    else if (unary)
        return 1;
    else 
        return 2;
}


unsigned NewBinaryOperator::MaximumOperands() const 
{ 
    if (IsMultiary())
        return std::numeric_limits<unsigned>::max();
    else 
        return 2;
}

void NewBinaryOperator::AddOperand(std::string& str, unsigned index, const Expression& operand) const
{
    bool first = index==0;
    if (!first)
        str += UnicodeToUtf8(op.sw.unicode);
    
    if (NeedsBracesAround(operand, index))
        str += std::format("({})", to_string(operand));
    else 
        str += to_string(operand);
}

const NewUnaryOperator* NewBinaryOperator::Unary() const
{
    return unary;
}

void NewBinaryOperator::SetInvertible(const NewBinaryOperator& inversion)
{
    inverseLeft = &inversion;
    inverseRight = &inversion;
}

void NewBinaryOperator::SetInvertible(const NewBinaryOperator& left, const NewBinaryOperator& right)
{
    inverseLeft = &left;
    inverseRight = &right;
}

FoldOperation NewBinaryOperator::InvertLeft(Expression&& lhs, Expression&& rhs) const
{
    if (!rhs && unary)
        return unary->InvertLeft(std::move(lhs), std::move(rhs));
    if (!inverseLeft)
        return FoldOperation();
    return FoldOperation(*inverseLeft, Tuple{ std::move(lhs), std::move(rhs)});    // TODO if rhs is a generic operation of the same type, then add all the elements
} 

FoldOperation NewBinaryOperator::InvertRight(Expression&& lhs, Expression&& rhs) const
{
    if (!lhs && unary)
        return unary->InvertRight(std::move(rhs), std::move(lhs));
    if (!inverseRight)
        return FoldOperation();
    return FoldOperation(*inverseRight, Tuple{ std::move(lhs), std::move(rhs)});    // TODO if lhs is a generic operation of the same type, then add all the elements
}

}