#include "Logic/Disjunction.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{

class Or : public NewBinaryOperator
{
public:
    Or() : NewBinaryOperator(L'∨', true)
    {
        static const Expression _identity{False};
        static const Expression _absorb{True};
        identity = &_identity;
        absorb = &_absorb;
        precedence = 20;
        description = "or";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return *container | rhs.Get<Container>();
        if (rhs == False)
            return lhs;
        if (lhs == False)
            return rhs;
        return lhs.Get<Boolean>() | rhs;
    }

    Expression Infer(const GenericOperation& operation, const Knowledge& knowledge,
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

GenericOperation Disjunction(std::initializer_list<Expression> operands)
{
    static const Or disjunction;
    return GenericOperation(disjunction, operands);
}

}
