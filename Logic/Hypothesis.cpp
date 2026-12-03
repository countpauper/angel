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
    if (Conjunction* conj = antecedent.GetIf<Conjunction>())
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
        return Conjunction(*this).Simplify();
    }
}

}
