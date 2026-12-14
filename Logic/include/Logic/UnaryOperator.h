#pragma once

#include "Logic/Operator.h"
#include "Logic/OperatorFactory.h"

namespace Angel::Logic
{
class Expression;
class FoldOperation;

class UnaryOperator : public Operator
{
public:
    explicit UnaryOperator(wchar_t c, bool comparator=false);
    Tuple operator()(const Tuple& operands) const override;
    unsigned MinimumOperands() const override;
    unsigned MaximumOperands() const override;
    virtual Expression operator()(const Expression& operand) const = 0;
    void AddOperand(std::string& str, unsigned index, const Expression& operand) const override;
    const UnaryOperator* Unary() const override;
    void SelfInvertible();
    void SetInvertible(const UnaryOperator& inverse);
    FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const override; 
    FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const override; 
    static inline const UnaryOperator& Find(wchar_t tag) { return OperatorFactory::Get().FindUnary(tag); }
    static inline const UnaryOperator& Find(std::string_view tag) { return OperatorFactory::Get().FindUnary(tag); }
protected:
    const UnaryOperator* inverse=nullptr;

};

}

