#pragma once

#include "Logic/NewOperator.h"

namespace Angel::Logic
{

class NewBinaryOperator: public NewOperator 
{
public:
    NewBinaryOperator(wchar_t code, bool multiary=false);
    ~NewBinaryOperator();
    virtual Expression operator()(const Expression& lhs, const Expression& rhs) const = 0;
    Tuple operator()(const Tuple& operands) const override;
    unsigned MinimumOperands() const override;
    void AddOperand(std::string& str, unsigned index, const Expression& operand) const override;
    static inline const NewBinaryOperator& Find(wchar_t tag) { return static_cast<const NewBinaryOperator&>(NewOperator::Find(tag, false)); }
    const NewUnaryOperator* Unary() const override;
    bool SetCommutativeInvertible(const wchar_t inversion);
    bool SetInvertible(const wchar_t leftInversion, const wchar_t rightInversion);
    FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const override; 
    FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const override; 
protected:
    NewBinaryOperator* FindInverse(wchar_t tag) const;

    Tuple LeftFoldCommutative(const Tuple& operands) const;
    Tuple LeftFoldNonCommutative(const Tuple& operands) const; 
    Tuple RightFoldNonCommutative(const Tuple& operands) const; 
    Tuple LeftFoldInvertSubsequent(const Tuple& operands) const;
    Tuple RightFoldInvertSubsequent(const Tuple& operands) const; 

    const NewUnaryOperator* unary;
    const NewBinaryOperator* inverseLeft=nullptr;
    const NewBinaryOperator* inverseRight=nullptr;
    // not used bool associative = false;   // grouping/order of operations does not matter (as long as sequential or commutative)
    bool right_fold = false;    // With >=3 operands, fold (start computing) from right to left
    bool associative = true;
    enum class Commutative
    {
        No=0,   // not commutative. order of operands can't be changed
        Yes,    // All operands can be swapped
        InvertSubsequent // commutative for multiary, by inverting the operator for operands after the first 
    };
    Commutative commutative = Commutative::No;   // order of operations doesn't matter. operations can be done in any order 
    const Expression* identity;
    const Expression* absorb;
};

std::string UnicodeToUtf8(wchar_t tag);

}

