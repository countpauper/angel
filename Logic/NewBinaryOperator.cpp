#include "Logic/NewBinaryOperator.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{


NewBinaryOperator::NewBinaryOperator(wchar_t code, bool multiary) 
    : NewOperator(code, multiary?3:2) 
{
}

NewBinaryOperator::~NewBinaryOperator() = default;

Tuple NewBinaryOperator::LeftFoldCommutative(const Tuple& operands) const 
{
    Tuple result;
    Expression constant;
    for(const auto &rhs: operands)
    {
        if (rhs.IsConstant())
        {
            if (constant) 
            {
                constant = (*this)(constant, rhs);
            }
            else 
            {
                constant = rhs;
            }

            if (absorb && *absorb == constant)
            {
                return Tuple({constant});
            }
            if (!result.empty() && identity && *identity == constant)
            {
                constant = Expression();
            }
        }
        else 
        {
            result.Add(std::move(Expression(rhs)));
        }
    }
    if (constant) 
        result.Add(std::move(constant));
    else if (result.empty() && identity)
        result.Add(std::move(Expression(*identity)));

    return result;
}

Tuple NewBinaryOperator::LeftFoldNonCommutative(const Tuple& operands) const 
{
    assert(false);  // Not implemented
    return operands;
}

Tuple NewBinaryOperator::RightFoldNonCommutative(const Tuple& operands) const 
{
    assert(false);  // Not implemented
    return operands;
}

Tuple NewBinaryOperator::LeftFoldInvertSubsequent(const Tuple& operands) const 
{
    assert(inverseLeft);    // LeftFoldInvert must have an inverse operator

    Tuple result;
    Expression constant;
    for(const auto &rhs: operands)
    {
        if (rhs.IsConstant())
        {
            if (constant) 
            {
                if (result.empty())
                    constant = (*this)(constant, rhs);
                else 
                    constant = (*inverseLeft)(constant, rhs);
            }
            else 
            {
                constant = rhs;
            }

            if (absorb && *absorb == constant)
            {
                return Tuple({constant});
            }
            if (identity && *identity == constant)
            {
                constant = Expression();
            }
        }
        else 
        {
            if (constant)
                result.Add(std::move(constant));
            result.Add(Expression(rhs));
        }
    }
    if (constant) 
        result.Add(std::move(constant));
    else if (result.empty() && identity)
        result.Add(std::move(Expression(*identity)));

    return result;
}

Tuple NewBinaryOperator::RightFoldInvertSubsequent(const Tuple& operands) const 
{
    assert(false);  // Not implemented
    return operands;
}



Tuple NewBinaryOperator::operator()(const Tuple& operands) const
{
    if (operands.size()==1)
    {
        if (unary)
            return (*unary)(operands);
        else 
            return operands;
    }

    // TODO instead of this complexity, consider if there is a class hierarchy that can deal with this
    if (commutative == Commutative::Yes) 
    {
        assert(associative);    // if commutative and associative, left or right fold doesn't matter
        return LeftFoldCommutative(operands);
    } 
    else if (commutative == Commutative::No)
    {
        if (right_fold)
            return RightFoldNonCommutative(operands);
        else 
            return LeftFoldNonCommutative(operands);
    }
    else if (commutative == Commutative::InvertSubsequent) 
    {
        if (right_fold)
        {
            return RightFoldInvertSubsequent(operands);
        }
        else 
        {
            return LeftFoldInvertSubsequent(operands);
        }
    }
    else 
    {
        assert(false); // unimplemented type
        return operands;
    }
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
        return unary->InvertRight(std::move(lhs), std::move(rhs));
    if (!inverseRight)
        return FoldOperation();
    return FoldOperation(*inverseRight, Tuple{ std::move(rhs), std::move(lhs)});    // TODO if lhs is a generic operation of the same type, then add all the elements
}

}