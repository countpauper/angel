#include "Logic/UnaryOperator.h"
#include "Logic/Expression.h"
#include <cassert>

namespace Angel::Logic
{

UnaryOperator::UnaryOperator(wchar_t c, bool comparator) 
    : Operator(c, 1, false, comparator) 
{
}

Tuple UnaryOperator::operator()(const Tuple& operands) const
{
    if (operands.empty())
        throw std::invalid_argument(std::format("Missing operand for unary operator {}", std::string(*this)));
    if (operands.size()>1)
        throw std::invalid_argument(std::format("Too many operands ({}) for unary operator {}", operands.size(), std::string(*this)));
    return Tuple{(*this)(operands.front())};
}

unsigned UnaryOperator::MinimumOperands() const 
{ 
    return 1; 
}

unsigned UnaryOperator::MaximumOperands() const
{
    return 1;
}

void UnaryOperator::AddOperand(std::string& str, unsigned index, const Expression& operand) const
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

const UnaryOperator* UnaryOperator::Unary() const
{
    return nullptr;
}


void UnaryOperator::SelfInvertible()
{
    inverse = this;
}


void UnaryOperator::SetInvertible(const UnaryOperator& inverse)
{
    this->inverse = &inverse;
}

FoldOperation UnaryOperator::InvertLeft(Expression&& lhs, Expression&& rhs) const
{
    if (!inverse)
        return FoldOperation();  // not invertible 

    assert(!rhs);   // Should only provide one
    assert(inverse->IsUnary());
    return FoldOperation(*inverse, std::move(lhs));
} 

FoldOperation UnaryOperator::InvertRight(Expression&& lhs, Expression&& rhs) const
{
    return InvertLeft(std::move(rhs), std::move(lhs));
}


}