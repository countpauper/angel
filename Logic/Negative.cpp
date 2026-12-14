#include "Logic/Negative.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{
    
class NegativeOp : public UnaryOperator
{

public:
    NegativeOp() : UnaryOperator(L'-')
    {
        precedence = 75; 
        description = "negative";
        SelfInvertible();
    }
    Expression operator()(const Expression& operand) const override 
    {
        if (auto maybeNumber = operand.GetIf<Number>()) 
        {
            return -(*maybeNumber);
        }
        else 
        {
            return Negative(operand);
        }
    }
};

const UnaryOperator& OperatorFactory::Negative()
{
    static const NegativeOp neg;
    return neg;
}

FoldOperation Negative(Expression &&operand)
{
    return FoldOperation(OperatorFactory::Negative(), operand);
}

FoldOperation Negative(const Expression &operand)
{
    return FoldOperation(OperatorFactory::Negative(), operand);
}

}
