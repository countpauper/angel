#include "Logic/Negation.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{
    
class Negate : public UnaryOperator
{

public:
    Negate() : UnaryOperator(L'¬')
    {
        precedence = 40; 
        altTag = "~";
        description = "negate";
        SelfInvertible();
    }
    Expression operator()(const Expression& operand) const override 
    {
        if (auto maybeBool = operand.TryCast<Boolean>()) 
        {
            return Boolean(!bool(*maybeBool));
        }
        else 
        {
            return Negation(operand);
        }
    }
};

const UnaryOperator& OperatorFactory::Negate()
{
    static const Logic::Negate neg;
    return neg;
}

FoldOperation Negation(Expression &&operand)
{
    return FoldOperation(OperatorFactory::Negate(), operand);
}

FoldOperation Negation(const Expression &operand)
{
    return FoldOperation(OperatorFactory::Negate(), operand);
}

}
