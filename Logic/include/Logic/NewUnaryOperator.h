#pragma once

#include "Logic/NewOperator.h"
#include "Logic/OperatorFactory.h"

namespace Angel::Logic
{
class Expression;
class FoldOperation;

class NewUnaryOperator : public NewOperator
{
public:
    explicit NewUnaryOperator(wchar_t c, bool comparator=false);
    Tuple operator()(const Tuple& operands) const override;
    unsigned MinimumOperands() const override;
    unsigned MaximumOperands() const override;
    virtual Expression operator()(const Expression& operand) const = 0;
    void AddOperand(std::string& str, unsigned index, const Expression& operand) const override;
    const NewUnaryOperator* Unary() const override;
    void SelfInvertible();
    void SetInvertible(const NewUnaryOperator& inverse);
    FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const override; 
    FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const override; 
    static inline const NewUnaryOperator& Find(wchar_t tag) { return OperatorFactory::Get().FindUnary(tag); }
protected:
    const NewUnaryOperator* inverse=nullptr;

};

}

