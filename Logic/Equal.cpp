#include "Logic/Equal.h"
#include "Logic/Internal/Filter.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class IfEqual : public NewUnaryOperator
{
public:
    IfEqual() : NewUnaryOperator(L'=', true)
    {
        precedence = 5; 
        description = "if equal";
    }

    Expression operator()(const Expression& operand) const override 
    {
        return Equation({operand});    // TODO how to check this with only one operand
    }
};

const NewUnaryOperator& OperatorFactory::IfEqual() 
{
    static const Logic::IfEqual op;
    return op;
}

class Equal : public Ordering
{
public:
    Equal() : Ordering(L'=', true, true)
    {
        unary = &OperatorFactory::IfEqual();
        commutative = true;
        precedence = 10;
        description = "equal";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        auto rhCast = rhs.TryCast(lhs.AlternativeTypeId()); // TODO perhaps Ordering should cast all to the first constant type in the sequence 
        if (rhCast)
        {
            if (lhs == rhCast)
                return True;
            else
                return False;
        }
        else 
        {
            return Equation({lhs, rhs});
        }
    }    
};

const NewBinaryOperator& OperatorFactory::Equal()
{
    static const Logic::Equal op;
    return op;
}

FoldOperation Equation(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Equal(),  Tuple(operands));
}

const FoldOperation* AsEquation(const Expression& e)
{
    const auto * fold = e.GetIf<FoldOperation>();
    if (!fold) 
        return fold;
    if (fold->GetOperator() != OperatorFactory::Equal())
        return nullptr;
    return fold;
}   

}