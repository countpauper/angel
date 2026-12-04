#include "Logic/Hypothesis.h"
#include "Logic/Expression.h"
#include "Logic/Conjunction.h"

namespace Angel::Logic {



Hypothesis Hypothesis::Antecedent(Expression&& antecedent)
{
    if (antecedent == True)
    {
        return Hypothesis();    
    }
    
    Hypothesis hypothesis;
    auto* conj = antecedent.GetIf<GenericOperation>();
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

}
