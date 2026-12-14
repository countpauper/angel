#include "Logic/GreaterEqual.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Internal/Filter.h"

namespace Angel::Logic
{

class IfGreaterEqual : public Filter
{
public:
    IfGreaterEqual() : Filter(L'≥')
    {
        precedence = 5;
        altTag = ">=";
        description = "if greater or equal";
    }

    Expression operator()(const Expression& operand) const override
    {
        return GreaterEqual({operand});
    }
};

const UnaryOperator& OperatorFactory::IfGreaterEqual()
{
    static const Logic::IfGreaterEqual op;
    return op;
}

class BiggerEqual : public NonCommutativeOrdering
{
public:
    BiggerEqual() : NonCommutativeOrdering(L'≥', true, true)
    {
        unary = &OperatorFactory::IfGreaterEqual();
        precedence = 10;
        altTag = ">=";
        description = "greater or equal";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        return Boolean(lhs >= rhs);
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        if (!operation.Assumptions().empty())
            return Association(True, operation);
        return Operator::Infer(operation, knowledge, hypothesis, trace).Simplify();
    }
};

const BinaryOperator& OperatorFactory::GreaterEqual()
{
    static const Logic::BiggerEqual op;
    return op;
}

FoldOperation GreaterEqual(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::GreaterEqual(), Tuple(operands));
}

}
