#include "Logic/Operator.h"
#include "Logic/Expression.h"
#include <string>
#include <codecvt>

namespace Angel::Logic
{

std::string UnicodeToUtf8(wchar_t tag)
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    static std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>, wchar_t> wchar_conv;
    wchar_t wstr[2] { tag, 0};
    return wchar_conv.to_bytes(wstr);
#pragma GCC diagnostic pop
}

class NoneOperator : public Operator
{
public:
    unsigned MinimumOperands() const override
    {
        return 0;
    }
    unsigned MaximumOperands() const override
    {
        return 0;
    }    
    Tuple operator()(const Tuple& operands) const override
    {
        return Tuple();
    }
    void AddOperand(std::string& str, unsigned index, const Expression& operand) const
    {
    }

    const UnaryOperator* Unary() const override
    {
        return nullptr;
    }

    FoldOperation InvertLeft(Expression&&, Expression&&) const 
    {
        return FoldOperation();
    }
    FoldOperation InvertRight(Expression&&, Expression&&) const 
    {
        return FoldOperation();
    }
};

static NoneOperator noneOperator;
const Operator& Operator::none = noneOperator;

Operator::Operator()
    : op{.id=0}
{
}

Operator::operator std::string() const
{
    return UnicodeToUtf8(op.sw.unicode);
}

bool Operator::MatchesTag(std::string_view tag) const
{
    return !tag.empty() && (altTag == tag || std::string(*this) == tag);
}

Operator::operator bool() const
{
    return op.id!=0;
}

std::size_t Operator::Hash() const
{
    return op.id;
}

bool Operator::operator==(const Operator& rhs) const
{
    return (op.id == rhs.op.id);
}

Expression Operator::Matches(const Expression& lhs, const Expression& rhs, const Hypothesis& hypothesis) const
{
    return Equation({lhs.Substitute(hypothesis), rhs.Substitute(hypothesis)});
}

bool Operator::IsUnary() const
{
    return op.sw.operands == 1;
}

bool Operator::IsMultiary() const
{
    return op.sw.operands == 3;
}

bool Operator::IsPostfix() const 
{ 
    return op.sw.postfix; 
}

bool Operator::IsComparator() const
{
    return op.sw.comparison;
}

bool Operator::IsAssociative() const
{
    return associative;
}

std::string_view Operator::Description() const
{
    if (!description.empty())
        return description;
    else
        return UnicodeToUtf8(op.sw.unicode);
}

unsigned Operator::Precedence() const
{
    return precedence;
}


bool Operator::NeedsBracesAround(const Expression& expression, unsigned index) const
{
    bool first = index==0;
    if (const auto* variable = expression.GetIf<Variable>())
    {
        const auto& expressionOperator = variable->GetOperator();
        if (expressionOperator.Precedence() < Precedence())
            return true;
        if (!first && expressionOperator.Precedence() == Precedence())
            return true; 
    }
    if (const auto* newOperation = expression.GetIf<FoldOperation>())
    {
        const auto& expressionOperator = newOperation->GetOperator();
        if (!expressionOperator.IsUnary() && newOperation->size()<2)
            return false;
        if (expressionOperator.Precedence() < Precedence())
            return true;
        if (expressionOperator.Precedence() == Precedence() &&
            (!first || (!IsAssociative() && expressionOperator == *this)))
            return true; 
    }
    return false;
}

const UnaryOperator& OperatorFactory::FindUnary(wchar_t tag) const
{
    auto op = Find(Operator::Code{.sw{.unicode=tag, .operands=1, .postfix=false}});
    if (op)
        return dynamic_cast<const UnaryOperator&>(*op);
    op = Find(Operator::Code{.sw{.unicode=tag, .operands=1, .postfix=true}});
    if (op)
        return dynamic_cast<const UnaryOperator&>(*op);
    op = Find(Operator::Code{.sw{.unicode=tag, .operands=1, .comparison=true}});
    if (op)
        return dynamic_cast<const UnaryOperator&>(*op);
    throw std::invalid_argument(std::format("Unknown unary operator {}", UnicodeToUtf8(tag) ));
}

const UnaryOperator& OperatorFactory::FindUnary(std::string_view tag) const
{
    for (const auto& op : *this)
        if (op.IsUnary() && op.MatchesTag(tag))
            return dynamic_cast<const UnaryOperator&>(op);
    throw std::invalid_argument(std::format("Unknown unary operator {}", tag));
}

const BinaryOperator& OperatorFactory::FindBinary(wchar_t tag) const
{
    auto op = Find(Operator::Code{.sw{.unicode=tag, .operands=2, .comparison=false}});
    if (op)
        return dynamic_cast<const BinaryOperator&>(*op);
    op = Find(Operator::Code{.sw{.unicode=tag, .operands=3, .comparison=false}});
    if (op)
        return dynamic_cast<const BinaryOperator&>(*op);
    op = Find(Operator::Code{.sw{.unicode=tag, .operands=2, .comparison=true}});
    if (op)
        return dynamic_cast<const BinaryOperator&>(*op);
    op = Find(Operator::Code{.sw{.unicode=tag, .operands=3, .comparison=true}});
    if (op)
        return dynamic_cast<const BinaryOperator&>(*op);
    throw std::invalid_argument(std::format("Unknown binary operator {}", UnicodeToUtf8(tag) ));                    
}

const BinaryOperator& OperatorFactory::FindBinary(std::string_view tag) const
{
    for (const auto& op : *this)
        if (!op.IsUnary() && op.MatchesTag(tag))
            return dynamic_cast<const BinaryOperator&>(op);
    throw std::invalid_argument(std::format("Unknown binary operator {}", tag));
}

std::ostream& operator<<(std::ostream& os, const Operator& op)
{
    os << std::string(op);
    return os;
}

}