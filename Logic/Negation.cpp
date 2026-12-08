#include "Logic/Negation.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{
    
class Negate : public NewUnaryOperator
{

public:
    Negate() : NewUnaryOperator(L'¬')
    {
        precedence = 40; 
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

const NewUnaryOperator& OperatorFactory::Negate()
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
