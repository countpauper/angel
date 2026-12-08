#include "Logic/Division.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{

class Divide : public NewBinaryOperator
{
public:
    Divide() : NewBinaryOperator(L'÷', true)
    {
        static const Expression _identity{Integer(1)};
        identity = &_identity;
        // TODO 0 is left absorbing 
        precedence = 60; 
        commutative = Commutative::InvertSubsequent;
        // commutative = false;        description = "divide";
    }
    Expression operator()(const Expression& lhs, const Expression& rhs) const override 
    {
        if (const auto* lhNumber = lhs.GetIf<Number>())
        {
            return *lhNumber / rhs.Cast<Number>();
        }
        else 
        {
            assert(false); // possibly missing infer or shouldn't get here. Or perhaps during simplify? 
            return Division({lhs, rhs});
        }
    }
};

const NewBinaryOperator& OperatorFactory::Divide()
{
    static const Logic::Divide divide;
    return divide;
}

FoldOperation Division(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Divide(), operands);
}

}
