#include "Logic/FoldOperation.h"
#include "Logic/Expression.h"
#include <sstream>

namespace Angel::Logic
{

FoldOperation::FoldOperation()
    : Tuple()
    , ope(NewOperator::none)
{
}

FoldOperation::FoldOperation(const NewUnaryOperator& ope, const Expression& operand) 
    : Tuple({operand})
    , ope(ope)
{
}

FoldOperation::FoldOperation(const NewUnaryOperator& ope, Expression&& operand) 
    : Tuple()
    , ope(ope)
{
    Add(std::move(operand));
}

FoldOperation::FoldOperation(wchar_t tag, Expression&& operand)
    : FoldOperation(NewUnaryOperator::Find(tag), std::move(operand))
{
}

unsigned FoldOperation::Add(Expression&& operand)
{
    if (const auto* op = operand.GetIf<FoldOperation>())
    {
        if (ope.IsMultiary() && op->ope == ope) 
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
    if (o.ope != ope)
    {
        throw std::invalid_argument(std::format("Can't assign {} operation to {}", 
            o.ope.Description(), ope.Description()));
    }
    Base::operator=(o);
    return *this;
}

Expression FoldOperation::Simplify() const
{
    // TODO: Optimize moving contents into new 
    Tuple simple = Base::SimplifyItems();
    Tuple result(ope(simple));
    if (result.size()==1) 
    {
        std::cout << *this << "=" << result.front() << std::endl;
        return result.front();
    }
    else
    {
        std::cout <<  *this << "=" << std::string(ope) << " with " << result.size() << " operands " << std::endl;
        return FoldOperation(ope, std::move(result));
    }
}
Expression FoldOperation::Substitute(const Hypothesis& hypothesis) const
{
    return FoldOperation(ope, Tuple::SubstituteItems(hypothesis));
}

Expression FoldOperation::Matches(const Expression& e, const Hypothesis& hypothesis) const 
{
    if (ope.IsComparator() && ope != OperatorFactory::Equal() && size() == 1)
    {
        auto comparison = Substitute(hypothesis).Get<FoldOperation>();
        comparison.AddAt(comparison.begin(), e.Substitute(hypothesis));
        Hypothesis conditions;
        for (auto condition : hypothesis.Visible())
            conditions.Add(std::move(condition));
        conditions.Add(std::move(comparison));
        return conditions.Express();
    }
    return Equation({Substitute(hypothesis), e.Substitute(hypothesis)});
}

Expression FoldOperation::Infer(const class Knowledge& knowledge, const Hypothesis& hypothesis, Trace& trace) const
{
    return ope.Infer(*this, knowledge, hypothesis, trace);
}

Expression NewOperator::Infer(const FoldOperation& operation, const class Knowledge& knowledge,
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

const NewOperator& FoldOperation::GetOperator() const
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
    return ope == rhs.ope && Tuple::operator==(rhs);
}

FoldOperation::operator bool() const
{
    return bool(ope);
}

std::size_t FoldOperation::Hash() const
{
    return Tuple::Hash() ^ ope.Hash();
}



std::string to_string(const FoldOperation& c)
{
    std::stringstream ss;
    ss << c;
    return ss.str();
}

Expression RemainingOperands(const NewOperator& ope, std::ranges::input_range auto operands)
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
        return ope.InvertLeft(std::move(substitute), RemainingOperands(ope, std::ranges::subrange(it+1, end())));
    }
    else if (it == end()-1)
    {
        return ope.InvertRight(RemainingOperands(ope, std::ranges::subrange(begin(), it)), std::move(substitute));
    }
    else
    {
        return ope.InvertRight(RemainingOperands(ope, std::ranges::subrange(begin(), it)), 
            ope.InvertLeft(std::move(substitute), 
                RemainingOperands(ope, std::ranges::subrange(it+1, end()))));
    }
}

void FoldOperation::AddOperand(std::string& str, unsigned index, const Expression& e) const
{
    if (size() == 1 && ope.Unary())
        return ope.Unary()->AddOperand(str, index, e);
    ope.AddOperand(str, index, e);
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