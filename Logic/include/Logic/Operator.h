#pragma once

#include "Logic/Internal/Tuple.h"
#include <initializer_list>
#include <ranges>
#include <format>
#include <string_view>

namespace Angel::Logic
{
class Expression;
class FoldOperation;
class Hypothesis;

class Operator
{
public:
    Operator();
    virtual ~Operator() = default;
    operator std::string() const;
    bool operator==(const Operator& o) const;
    inline bool operator!=(const Operator& rhs) const { return !(*this == rhs); }
    operator bool() const;
    std::string_view Description() const;
    bool NeedsBracesAround(const Expression& expresison, unsigned index) const;
    unsigned Precedence() const;    
    virtual unsigned MinimumOperands() const = 0;
    virtual unsigned MaximumOperands() const = 0;
    virtual const class UnaryOperator* Unary() const = 0;
    virtual Expression Matches(const Expression& lhs, const Expression& rhs, const Hypothesis& hypothesis) const;

    bool IsUnary() const;
    bool IsMultiary() const;
    bool IsPostfix() const;
    bool IsComparator() const;
    bool IsAssociative() const;
    bool MatchesTag(std::string_view tag) const;

    virtual Tuple operator()(const Tuple& operands) const = 0;
    virtual Expression Infer(const FoldOperation& operation, const class Knowledge& knowledge,
        const Hypothesis& hypothesis, class Trace& trace) const;
    std::size_t Hash() const;
    virtual void AddOperand(std::string& str, unsigned index, const Expression& operand) const= 0;
    static const Operator& none;

    virtual FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const = 0; 
    virtual FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const = 0; 
protected:
    constexpr Operator(const wchar_t tag, uint8_t operands, bool postfix=false, bool comparator=false) :
        op{.sw{tag, operands, postfix, comparator, 0, 0}}
    {
    }
    void SetRightInvertible(Operator& inverse);
    void SetLeftInveritible(Operator& inverse);
    
protected:
    union Code
    {
        uint32_t id;
        struct __attribute__ ((packed)) 
        {
            wchar_t unicode; // 1 unicode char in the Basic Multilingual Plane.
            uint8_t operands:2; // noperator 0, unary, binary for pairs, 3 for multiary  
            bool postfix:1 = false;
            bool comparison:1 = false;
            uint8_t reserved:4 = 0;
            uint8_t reserved2 = 0;;
        } sw;
        bool operator<(const Code& other) const { return id < other.id; }
    };
    friend class OperatorFactory;
    Code op;
    bool associative = false;
    std::string_view altTag;
    std::string_view description;
    unsigned precedence;
};

std::string UnicodeToUtf8(wchar_t tag);

}

