#include "Logic/Negative.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{
    
class NegativeOp : public NewUnaryOperator
{

public:
    NegativeOp() : NewUnaryOperator(L'-')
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

const NewUnaryOperator& OperatorFactory::Negative()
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
