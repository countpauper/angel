#include "Logic/Conjunction.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{

class And : public NewBinaryOperator
{
public:
    And() : NewBinaryOperator(L'∧', true)
    {
        static const Expression _identity{True};
        static const Expression _absorb{False};
        identity = &_identity;
        absorb = &_absorb;
        precedence = 30;
        description = "and";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return *container & rhs.Get<Container>();
        if (const auto* boolean = lhs.GetIf<Boolean>())
            return *boolean & rhs;
        if (rhs == True)
            return True;
        return Conjunction({lhs, rhs});
    }

    Expression Infer(const GenericOperation& operation, const Knowledge& knowledge,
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

GenericOperation Conjunction(std::initializer_list<Expression> operands)
{
    return Conjunction(Tuple(operands));
}

GenericOperation Conjunction(Tuple operands)
{
    static const And conjunction;
    return GenericOperation(conjunction, std::move(operands));
}

}
