#include "Logic/Conjunction.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class And : public CommutativeLeft
{
public:
    And() : CommutativeLeft(L'∧', true)
    {
        associative = true;
        static const Expression _identity{True};
        static const Expression _absorb{False};
        identity = &_identity;
        absorb = &_absorb;
        precedence = 30;
        altTag = "&";
        description = "and";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return *container & rhs.Get<Container>();
        if (rhs == False)
            return False;
        if (lhs == True)
            return rhs;
        if (const auto boolean = lhs.TryCast<Boolean>())
            return *boolean & rhs;
        if (rhs == True)
            return lhs;
        return Conjunction({lhs, rhs});
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        Expression result;
        for (const auto& item : operation)
        {
            Expression inferred = item.Infer(knowledge, hypothesis, trace);
            if (result == True && inferred.Simplify().Cast<Boolean>() == False)
                return False;
            if (result)
                result = (*this)(result, inferred);
            else
                result = inferred;
        }
        return result ? result : Expression(True);
    }
};

FoldOperation Conjunction(std::initializer_list<Expression> operands)
{
    return Conjunction(Tuple(operands));
}


const BinaryOperator& OperatorFactory::And()
{
    static const Logic::And op;
    return op;
}

FoldOperation Conjunction(Tuple operands)
{
    return FoldOperation(OperatorFactory::And(), std::move(operands));
}

}
