#include "Logic/FoldOperation.h"
#include "Logic/Expression.h"
#include <sstream>

namespace Angel::Logic
{

FoldOperation::FoldOperation()
    : Tuple()
    , ope(Operator::none)
{
}

FoldOperation::FoldOperation(const UnaryOperator& ope, const Expression& operand)
    : Tuple({operand})
    , ope(ope)
{
}

FoldOperation::FoldOperation(const UnaryOperator& ope, Expression&& operand)
    : Tuple()
    , ope(ope)
{
    Add(std::move(operand));
}

static const Operator& FindUnaryOperation(wchar_t tag)
{
    const auto& unary = UnaryOperator::Find(tag);
    if (unary.IsComparator())
        return BinaryOperator::Find(tag);
    return unary;
}

FoldOperation::FoldOperation(wchar_t tag, Expression&& operand)
    : ope(FindUnaryOperation(tag))
{
    Add(std::move(operand));
}

unsigned FoldOperation::Add(Expression&& operand)
{
    if (const auto* op = operand.GetIf<FoldOperation>())
    {
        if (ope.get().IsMultiary() && ope.get().IsAssociative() && op->ope.get() == ope.get())
        {
            unsigned total = 0;
            for(auto& item: *op)
            {
                total += Add(std::move(item));
            }
            return total;
        }
    }
    return Tuple::Add(std::move(operand));    
}

unsigned FoldOperation::Add(const Expression& operand)
{
    // TODO: this can probably be optimized
    Expression copy(operand);
    return Add(std::move(copy));
}

FoldOperation& FoldOperation::operator=(const FoldOperation& o)
{
    ope = o.ope;
    Base::operator=(o);
    return *this;
}

Expression FoldOperation::Simplify() const
{
    // TODO: Optimize moving contents into new 
    Tuple simple = Base::SimplifyItems();
    Tuple result(ope.get()(simple));
    if (result.size()==1) 
    {
        std::cout << *this << "=" << result.front() << std::endl;
        return result.front();
    }
    else
    {
        std::cout <<  *this << "=" << std::string(ope.get()) << " with " << result.size() << " operands " << std::endl;
        return FoldOperation(ope, std::move(result));
    }
}
Expression FoldOperation::Substitute(const Hypothesis& hypothesis) const
{
    return FoldOperation(ope, Tuple::SubstituteItems(hypothesis));
}

Expression FoldOperation::Matches(const Expression& e, const Hypothesis& hypothesis) const 
{
    if (ope.get().Unary() && size() == 1)
        return ope.get().Unary()->Matches(*this, e, hypothesis);
    else 
        return ope.get().Matches(*this, e, hypothesis);
}

Expression FoldOperation::Infer(const class Knowledge& knowledge, const Hypothesis& hypothesis, Trace& trace) const
{
    return ope.get().Infer(*this, knowledge, hypothesis, trace);
}

Expression Operator::Infer(const FoldOperation& operation, const class Knowledge& knowledge,
    const Hypothesis& hypothesis, Trace& trace) const
{
    if (MinimumOperands()==0 && operation.empty())
        return FoldOperation(*this, Tuple());

    FoldOperation result(*this, Tuple{operation.front().Infer(knowledge, hypothesis, trace)});
    result.reserve(operation.size());

    std::transform(operation.begin()+1, operation.end(), std::back_inserter(result), [&knowledge, &hypothesis, &trace](const Expression& operand)
    {
        return operand.Infer(knowledge, hypothesis, trace);
    });
    return result;

}

const Operator& FoldOperation::GetOperator() const
{
    return ope;
}

std::string FoldOperation::Summary() const
{
    auto terms = size();
    if (terms==1)
        return std::format("{} with {} term", GetOperator().Description(), terms);
    else 
        return std::format("{} with {} terms", GetOperator().Description(), terms);
}    

bool FoldOperation::operator==(const FoldOperation& rhs) const
{
    return ope.get() == rhs.ope.get() && Tuple::operator==(rhs);
}

FoldOperation::operator bool() const
{
    return bool(ope.get());
}

std::size_t FoldOperation::Hash() const
{
    return Tuple::Hash() ^ ope.get().Hash();
}



std::string to_string(const FoldOperation& c)
{
    std::stringstream ss;
    ss << c;
    return ss.str();
}

Expression RemainingOperands(const Operator& ope, std::ranges::input_range auto operands)
{
    if (std::ranges::empty(operands)) 
        return Expression();
    if (std::ranges::size(operands) == 1)
        return *operands.begin();
    else 
        return FoldOperation(ope, operands);
}

FoldOperation FoldOperation::Solve(const Expression& target, Expression&& substitute) const
{
    auto it = Find(target);
    if (it == end())
        return FoldOperation();  // can't be solved, return NULL operation indicates failure 
    if (it == begin())
    {
        return ope.get().InvertLeft(std::move(substitute), RemainingOperands(ope, std::ranges::subrange(it+1, end())));
    }
    else if (it == end()-1)
    {
        return ope.get().InvertRight(RemainingOperands(ope, std::ranges::subrange(begin(), it)), std::move(substitute));
    }
    else
    {
        return ope.get().InvertRight(RemainingOperands(ope, std::ranges::subrange(begin(), it)), 
            ope.get().InvertLeft(std::move(substitute), 
                RemainingOperands(ope, std::ranges::subrange(it+1, end()))));
    }
}

void FoldOperation::AddOperand(std::string& str, unsigned index, const Expression& e) const
{
    if (size() == 1 && ope.get().Unary())
        return ope.get().Unary()->AddOperand(str, index, e);
    ope.get().AddOperand(str, index, e);
}


FoldOperation::operator std::string() const
{
    std::string result;
    unsigned index = 0;
    for(const auto& obj: *this)
    {
        AddOperand(result, index++, obj);
    }
    return result;
}

std::ostream& operator<<(std::ostream& os, const FoldOperation& operation)
{
    os << std::string(operation);
    return os;
}

void PrintTo(const FoldOperation& op, ::std::ostream* os)
{
    *os << op;
}

}