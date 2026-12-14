#include "Logic/NewUnaryOperator.h"
#include "Logic/Expression.h"
#include <cassert>

namespace Angel::Logic
{

NewUnaryOperator::NewUnaryOperator(wchar_t c, bool comparator) 
    : NewOperator(c, 1, false, comparator) 
{
}

Tuple NewUnaryOperator::operator()(const Tuple& operands) const
{
    if (operands.empty())
        throw std::invalid_argument(std::format("Missing operand for unary operator {}", std::string(*this)));
    if (operands.size()>1)
        throw std::invalid_argument(std::format("Too many operands ({}) for unary operator {}", operands.size(), std::string(*this)));
    return Tuple{(*this)(operands.front())};
}

unsigned NewUnaryOperator::MinimumOperands() const 
{ 
    return 1; 
}

unsigned NewUnaryOperator::MaximumOperands() const
{
    return 1;
}

void NewUnaryOperator::AddOperand(std::string& str, unsigned index, const Expression& operand) const
{
    std::string result;
    if (NeedsBracesAround(operand, op.sw.postfix?0:index))
        result = std::format("({})", to_string(operand));
    else 
        result = to_string(operand);
    if (op.sw.postfix)
    {
        str += result+ UnicodeToUtf8(op.sw.unicode);
    }
    else 
    {
        str += UnicodeToUtf8(op.sw.unicode) + result;
    }    
}

const NewUnaryOperator* NewUnaryOperator::Unary() const
{
    return nullptr;
}


void NewUnaryOperator::SelfInvertible()
{
    inverse = this;
}


void NewUnaryOperator::SetInvertible(const NewUnaryOperator& inverse)
{
    this->inverse = &inverse;
}

FoldOperation NewUnaryOperator::InvertLeft(Expression&& lhs, Expression&& rhs) const
{
    if (!inverse)
        return FoldOperation();  // not invertible 

    assert(!rhs);   // Should only provide one
    assert(inverse->IsUnary());
    return FoldOperation(*inverse, std::move(lhs));
} 

FoldOperation NewUnaryOperator::InvertRight(Expression&& lhs, Expression&& rhs) const
{
    return InvertLeft(std::move(rhs), std::move(lhs));
}


}