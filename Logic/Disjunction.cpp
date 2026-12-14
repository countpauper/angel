#include "Logic/Disjunction.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class Or : public CommutativeLeft
{
public:
    Or() : CommutativeLeft(L'∨', true)
    {
        associative = true;
        static const Expression _identity{False};
        static const Expression _absorb{True};
        identity = &_identity;
        absorb = &_absorb;
        precedence = 20;
        altTag = "|";
        description = "or";

    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return *container | rhs.Get<Container>();
        if (rhs == True)
            return True;
        if (lhs == False)
            return rhs;
        if (const auto boolean = lhs.TryCast<Boolean>())
            return *boolean | rhs;
        if (rhs == False)
            return lhs;
        return Disjunction({lhs, rhs});
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        Expression result;
        for (const auto& item : operation)
        {
            Expression inferred = item.Infer(knowledge, hypothesis, trace);
            if (result == False && inferred.Simplify().Cast<Boolean>() == True)
                return inferred;
            if (result)
                result = (*this)(result, inferred);
            else
                result = inferred;
        }
        return result ? result : Expression(False);
    }
};

const BinaryOperator& OperatorFactory::Or()
{
    static const Logic::Or op;
    return op;
}

FoldOperation Disjunction(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Or(), operands);
}

}
