#pragma once

#include "Logic/Internal/Tuple.h"
#include "Operator.h"
#include "UnaryOperator.h"
#include "BinaryOperator.h"
#include <initializer_list>
#include <ranges>
#include <map>
#include <format>
#include <functional>

namespace Angel::Logic
{
class Expression;

class FoldOperation : public Tuple
{
public:
    FoldOperation();
    FoldOperation(const FoldOperation&) = default;
    FoldOperation(const UnaryOperator& ope, const Expression& operand);
    FoldOperation(const UnaryOperator& ope, Expression&& operand);
    FoldOperation(wchar_t tag, Expression&& operand);

    template <std::ranges::input_range R>
	FoldOperation(const Operator& ope, R operands)
        : ope(ope)
    {

        if (operands.size() < ope.MinimumOperands())
            throw std::invalid_argument(std::format("{} needs at least {} operands, not {}", ope.Description(), ope.MinimumOperands(), operands.size()));
        if (operands.size() > ope.MaximumOperands())
            throw std::invalid_argument(std::format("{} allows at most {} operands, not {}", ope.Description(), ope.MaximumOperands(), operands.size()));
        for(auto& operand: operands) 
        {
            Add(std::move(operand));
        }        
    }

    template <std::ranges::input_range R>
	FoldOperation(wchar_t tag, R operands) 
        : FoldOperation(BinaryOperator::Find(tag), std::move(operands))
    {
    }

    unsigned Add(Expression&& operand);
    unsigned Add(const Expression& operand);

    FoldOperation& operator=(const FoldOperation& e);

    // Reduce the number of operands by
    // 1) Applying the operator on any subsequent constants 
    // 2) Removing any redudant operands after an absorbing operand 
    // 3) reducing to a constant if there are only constant operands 
    Expression Simplify() const;
    Expression Substitute(const Hypothesis& hypothesis) const;
    Expression Matches(const Expression& e, const Hypothesis& hypothesis) const;
    Expression Infer(const class Knowledge& knowledge, const Hypothesis& hypothesis, Trace& trace) const;
    const Operator& GetOperator() const;
    FoldOperation Solve(const Expression& target, Expression&& substitute) const;
    std::string Summary() const;

    bool operator==(const FoldOperation& rhs) const;
    explicit operator bool() const; // not none operator

    template<typename T> 
    bool operator<(const T& rhs) const
    {
        std::hash<Expression> hasher;
        return Hash() < hasher(rhs);
    }
    std::size_t Hash() const;
    operator std::string() const;
protected:
    using Base=Tuple;
    void AddOperand(std::string& str, unsigned index, const Expression& e) const;
private:

    std::reference_wrapper<const Operator> ope;
};

std::ostream& operator<<(std::ostream& s, const FoldOperation& e);
// This helper is needed because google test printer prioritizes begin() end() 
void PrintTo(const FoldOperation&, ::std::ostream* os);

}
