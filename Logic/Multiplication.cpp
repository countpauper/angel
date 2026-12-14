#include "Logic/Multiplication.h"
#include "Logic/Expression.h"
#include <cassert>
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class Multiply : public CommutativeLeft
{
public:
    Multiply() : CommutativeLeft(L'⋅', true)
    {
        associative = true;
        static const Expression _identity{Integer(1)};
        identity = &_identity;
        static const Expression _absorb{Integer(0)};
        absorb = &_absorb;
        precedence = 60; 
        altTag = "*";
        description = "multiply";
    }
    Expression operator()(const Expression& lhs, const Expression& rhs) const override 
    {
        if (const auto* lhNumber = lhs.GetIf<Number>())
        {
            return *lhNumber * rhs.Cast<Number>();
        }
        else 
        {
            assert(false); // possibly missing infer or shouldn't get here. Or perhaps during simplify? 
            return Multiplication({lhs, rhs});
        }
    }
};

const BinaryOperator& OperatorFactory::Multiply()
{
    static const Logic::Multiply multiply;
    return multiply;
}

FoldOperation Multiplication(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Multiply(), operands);
}

}
