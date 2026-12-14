#include "Logic/Variable.h"
#include "Logic/Expression.h"
#include <iostream>
#include <cassert>

namespace Angel::Logic
{

class VariableOperator : public NewUnaryOperator
{
public:
    VariableOperator() : NewUnaryOperator(L'$')
    {
        precedence = 100;
        description = "value of";
    }

    Expression operator()(const Expression& operand) const override
    {
        return Variable(operand);
    }
};

Variable::Variable(const std::string_view name) :
	Individual(name.empty()?Expression():Id(name))
{
}

const NewOperator& Variable::GetOperator() const
{
    static const VariableOperator op;
    return op;
}

bool Variable::operator==(const Variable& var) const
{
	return Individual::operator==(var);
}

std::size_t Variable::Hash() const
{
    return Individual::Hash() ^ typeid(*this).hash_code();
}

Variable Variable::Simplify() const
{
    return *this;   
}


Set Variable::Assumptions() const 
{
    return Set{*this};
}

Expression Variable::Substitute(const Hypothesis& hypothesis) const
{
    if (empty())
        return *this;   // anonymous

    const auto substitutedName = (*this)->Substitute(hypothesis);
    const auto* id = substitutedName.GetIf<Id>();
    if (!id)
        return *this;   // variable variable 

    for (auto frame = &hypothesis; frame; frame = frame->Parent())
    {
        for(const auto& condition : frame->Local())
        {
            if (const auto* equation = AsEquation(condition))
            {
                if (equation->front() == *this)
                {
                    return equation->back().Substitute(*frame);
                }
                if (equation->back() == *this)
                {
                    return equation->front().Substitute(*frame);
                }
            }
        }
    }
    return *this;
}

Expression Variable::Matches(const Expression& e, const Hypothesis& hypothesis, bool reverse) const
{
    auto substitute = Substitute(hypothesis);
    if (const auto* stillVar = substitute.GetIf<Variable>())
    {
        if (stillVar->empty())
            return True;   // anonymous
        if (reverse)
            return Equation({*stillVar, e});
        else
            return Equation({e, *stillVar});
    }
    else 
    {
        return substitute.Matches(e, hypothesis);
    }
}


Expression Variable::Infer(const class Knowledge& k, const Hypothesis& hypothesis, Trace& trace) const
{
    for (auto frame = &hypothesis; frame; frame = frame->Parent())
    {
        for(const auto& substitution : frame->Local())
        {
            if (const auto* equation = AsEquation(substitution))
            {
                // Long equations are not yet supported as variable bindings.
                assert(equation->size()==2);
                if (equation->front() == *this)
                {
                    return equation->back().Infer(k, *frame, trace);
                }
                if (equation->back() == *this)
                {
                    return equation->front().Infer(k, *frame, trace);
                }
            }
        }
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Variable& var)
{
    os << std::string(var.GetOperator());
    if (var)
        os << Variable::OperandToString(var.GetOperator(), *var);
    return os;
}

}

