#include "Logic/Inequality.h"
#include "Logic/Expression.h"
#include "Logic/Internal/Filter.h"
#include "Logic/Internal/FoldStrategies.h"

namespace Angel::Logic
{

class IfUnequal : public Filter
{
public:
    IfUnequal() : Filter(L'≠')
    {
        precedence = 5;
        altTag = "!=";
        description = "if not equal";
    }

    Expression operator()(const Expression& operand) const override
    {
        return Inequality({operand});
    }
};

const UnaryOperator& OperatorFactory::IfUnequal()
{
    static const Logic::IfUnequal op;
    return op;
}

class Unequal : public CommutativeOrdering
{
public:
    Unequal() : CommutativeOrdering(L'≠', false, true)
    {
        unary = &OperatorFactory::IfUnequal();
        precedence = 10;
        altTag = "!=";
        description = "not equal";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        auto rhCast = rhs.TryCast(lhs.AlternativeTypeId());
        if (rhCast)
            return Boolean(lhs != rhCast);
        return Inequality({lhs, rhs});
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        if (!operation.Assumptions().empty())
            return Association(True, operation);
        return Operator::Infer(operation, knowledge, hypothesis, trace).Simplify();
    }
};

const BinaryOperator& OperatorFactory::Unequal()
{
    static const Logic::Unequal op;
    return op;
}

FoldOperation Inequality(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Unequal(), Tuple(operands));
}

}
