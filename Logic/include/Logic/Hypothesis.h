#pragma once 
#include "Logic/Set.h"

namespace Angel::Logic 
{
    
class Conjunction;
class Expression;
class Trace;
class Set;


class Hypothesis : public Set   // assumptions
{
public:
    using Set::Set;
    static Hypothesis Antecedent(Expression&& antecedent);
    Expression Express() const;

private:
};

}