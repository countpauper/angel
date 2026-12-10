#pragma once 
#include "Logic/Set.h"

namespace Angel::Logic 
{
    
class Expression;
class Trace;
class Set;


class Hypothesis : public Set   // assumptions
{
public:
    using Set::Set;
    // The parent must outlive its children and remain unchanged while they use it.
    Hypothesis Child(std::initializer_list<Expression> conditions = {}) const &;
    Hypothesis Child(std::initializer_list<Expression> conditions = {}) const && = delete;
    const Hypothesis* Parent() const;
    const Set& Local() const;
    Set Visible() const;
    static Hypothesis Antecedent(Expression&& antecedent);
    Expression Express() const;
    Expression ExpressVisible() const;

private:
    const Hypothesis* parent = nullptr;
};

}