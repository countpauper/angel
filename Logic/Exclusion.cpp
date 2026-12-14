#include "Logic/Exclusion.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class Xor : public CommutativeLeft
{
public:
    Xor() : CommutativeLeft(L'⊕', true)
    {
        associative = true;
        static const Expression _identity{False};
        identity = &_identity;
        absorb = nullptr;
        precedence = 20;
        altTag = "^";
        description = "xor";
        this->SetInvertible(*this);
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return *container ^ rhs.Get<Container>();
        if (auto boolean = lhs.TryCast<Boolean>())
            return *boolean ? Negation(rhs).Simplify() : rhs;
        if (auto boolean = rhs.TryCast<Boolean>())
            return *boolean ? Negation(lhs).Simplify() : lhs;
        return Exclusion({lhs, rhs});
    }


    
    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        Expression result;
        for (const auto& item : operation)
        {
            Expression inferred = item.Infer(knowledge, hypothesis, trace);
            if (result)
                result = (*this)(result, inferred);
            else
                result = inferred;
        }
        return result ? result : Expression(False);
    }
};

const BinaryOperator& OperatorFactory::Xor()
{
    static const Logic::Xor op;
    return op;
}

FoldOperation Exclusion(std::initializer_list<Expression> operands)
{
    return Exclusion(Tuple(operands));
}

FoldOperation Exclusion(Tuple operands)
{
    return FoldOperation(OperatorFactory::Xor(), std::move(operands));
}

}
