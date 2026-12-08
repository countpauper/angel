#pragma once

#include "Logic/Internal/Tuple.h"
#include <initializer_list>
#include <ranges>
#include <map>
#include <format>

namespace Angel::Logic
{
class Expression;
class FoldOperation;

class NewOperator;

class NewOperator
{
public:
    NewOperator();
    virtual ~NewOperator() = default;
    operator std::string() const;
    bool operator==(const NewOperator& o) const;
    operator bool() const;
    std::string_view Description() const;
    bool NeedsBracesAround(const Expression& expresison, unsigned index) const;
    unsigned Precedence() const;    
    virtual unsigned MinimumOperands() const = 0;
    virtual const class NewUnaryOperator* Unary() const = 0;
    bool IsUnary() const;
    bool IsMultiary() const;
    bool IsPostfix() const;
    bool IsComparator() const;

    virtual Tuple operator()(const Tuple& operands) const = 0;
    virtual Expression Infer(const FoldOperation& operation, const class Knowledge& knowledge,
        const Hypothesis& hypothesis, class Trace& trace) const;
    std::size_t Hash() const;
    virtual void AddOperand(std::string& str, unsigned index, const Expression& operand) const= 0;
    static const NewOperator& none;

    virtual FoldOperation InvertLeft(Expression&& lhs, Expression&& rhs) const = 0; 
    virtual FoldOperation InvertRight(Expression&& lhs, Expression&& rhs) const = 0; 
protected:
    constexpr NewOperator(const wchar_t tag, uint8_t operands, bool postfix=false, bool comparator=false) :
        op{.sw{tag, operands, postfix, comparator, 0, 0}}
    {
    }
    void SetRightInvertible(NewOperator& inverse);
    void SetLeftInveritible(NewOperator& inverse);
    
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
    std::string_view description;
    unsigned precedence;
};


class NewBinaryOperator;
class NewUnaryOperator;

class OperatorFactory 
{
public:
    OperatorFactory();
    static const OperatorFactory& Get();
    const NewOperator* Find(NewOperator::Code code) const;
    const NewUnaryOperator& FindUnary(wchar_t tag) const;
    const NewBinaryOperator& FindBinary(wchar_t tag) const;
    static const NewBinaryOperator& Sum();
    static const NewBinaryOperator& Subtract();
private:
    std::pair<NewOperator::Code, const NewOperator*> OperatorCode(const NewOperator& op);
    std::map<NewOperator::Code, const NewOperator*> all;
};

std::string UnicodeToUtf8(wchar_t tag);

}

