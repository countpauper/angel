#pragma once

#include "Logic/NewOperator.h"
#include "Logic/OperatorFactory.h"

namespace Angel::Logic
{

class NewBinaryOperator: public NewOperator 
{
public:
    NewBinaryOperator(wchar_t code, bool multiary=false, bool comparator=false);
    ~NewBinaryOperator();
    virtual Expression operator()(const Expression& lhs, const Expression& rhs) const = 0;
    Tuple operator()(const Tuple& operands) const override;
    unsigned MinimumOperands() const override;
    unsigned MaximumOperands() const override;

    void AddOperand(std::string& str, unsigned index, const Expression& operand) const override;
    static inline const NewBinaryOperator& Find(wchar_t tag) { return OperatorFactory::Get().FindBinary(tag); }
    const NewUnaryOperator* Unary() const override;
    void SetInvertible(const NewBinaryOperator& inverse);
    void SetInvertible(const NewBinaryOperator& left, const NewBinaryOperator& right);
    FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const override; 
    FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const override; 
protected:
    const NewBinaryOperator* FindInverse(wchar_t tag) const;
    virtual Tuple Fold(const Tuple& operands) const = 0;

    const NewUnaryOperator* unary;
    const NewBinaryOperator* inverseLeft=nullptr;
    const NewBinaryOperator* inverseRight=nullptr;
    const Expression* identity;
    const Expression* absorb;
};

std::string UnicodeToUtf8(wchar_t tag);

}

