#include "Logic/Hypothesis.h"
#include "Logic/Expression.h"
#include "Logic/Conjunction.h"

namespace Angel::Logic {

Hypothesis Hypothesis::Child(std::initializer_list<Expression> conditions) const &
{
    Hypothesis child(conditions);
    child.parent = this;
    return child;
}

const Hypothesis* Hypothesis::Parent() const
{
    return parent;
}

const Set& Hypothesis::Local() const
{
    return *this;
}

Set Hypothesis::Visible() const
{
    Set conditions = parent ? parent->Visible() : Set();
    for (auto condition : Local())
        conditions.Add(std::move(condition));
    return conditions;
}

Hypothesis Hypothesis::Antecedent(Expression&& antecedent)
{
    if (antecedent == True)
    {
        return Hypothesis();    
    }
    
    Hypothesis hypothesis;
    auto* conj = antecedent.GetIf<FoldOperation>();
    if (conj && conj->GetOperator() == Conjunction({}).GetOperator())
    {
        for(auto& condition : *conj)
        {
            hypothesis.Add(std::move(condition));
        }
    }
    else 
    {    
        hypothesis.Add(std::move(antecedent));
    }
    return hypothesis;
}

Expression Hypothesis::Express() const 
{ 
    if (empty())
        return True;
    if (size()==1)
    {
        return *begin();
    }
    else 
    {
        return Conjunction(Tuple(*this)).Simplify();
    }
}

Expression Hypothesis::ExpressVisible() const
{
    return Conjunction(Tuple(Visible())).Simplify();
}

}
