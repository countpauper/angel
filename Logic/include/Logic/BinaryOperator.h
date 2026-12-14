#pragma once

#include "Logic/Operator.h"
#include "Logic/OperatorFactory.h"

namespace Angel::Logic
{

class BinaryOperator: public Operator 
{
public:
    BinaryOperator(wchar_t code, bool multiary=false, bool comparator=false);
    ~BinaryOperator();
    virtual Expression operator()(const Expression& lhs, const Expression& rhs) const = 0;
    Tuple operator()(const Tuple& operands) const override;
    unsigned MinimumOperands() const override;
    unsigned MaximumOperands() const override;

    void AddOperand(std::string& str, unsigned index, const Expression& operand) const override;
    static inline const BinaryOperator& Find(wchar_t tag) { return OperatorFactory::Get().FindBinary(tag); }
    static inline const BinaryOperator& Find(std::string_view tag) { return OperatorFactory::Get().FindBinary(tag); }
    const UnaryOperator* Unary() const override;
    void SetInvertible(const BinaryOperator& inverse);
    void SetInvertible(const BinaryOperator& left, const BinaryOperator& right);
    FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const override; 
    FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const override; 
protected:
    const BinaryOperator* FindInverse(wchar_t tag) const;
    virtual Tuple Fold(const Tuple& operands) const = 0;

    const UnaryOperator* unary;
    const BinaryOperator* inverseLeft=nullptr;
    const BinaryOperator* inverseRight=nullptr;
    const Expression* identity;
    const Expression* absorb;
};

std::string UnicodeToUtf8(wchar_t tag);

}

