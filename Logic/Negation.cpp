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


FoldOperation Negation(Expression &&operand)
{
    static const Negate neg;
    return FoldOperation(neg, operand);
}

FoldOperation Negation(const Expression &operand)
{
    static const Negate neg;
    return FoldOperation(neg, operand);
}

}
