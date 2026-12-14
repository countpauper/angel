#include "Logic/LesserEqual.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Internal/Filter.h"

namespace Angel::Logic
{

class IfSmallerEqual : public Filter
{
public:
    IfSmallerEqual() : Filter(L'≤')
    {
        precedence = 5;
        altTag = "<=";
        description = "if lesser or equal";
    }

    Expression operator()(const Expression& operand) const override
    {
        return LesserEqual({operand});
    }
};

const UnaryOperator& OperatorFactory::IfSmallerEqual()
{
    static const Logic::IfSmallerEqual op;
    return op;
}

class SmallerEqual : public NonCommutativeOrdering
{
public:
    SmallerEqual() : NonCommutativeOrdering(L'≤', true, true)
    {
        unary = &OperatorFactory::IfSmallerEqual();
        precedence = 10;
        altTag = "<=";
        description = "lesser or equal";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        return Boolean(lhs <= rhs);
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        if (!operation.Assumptions().empty())
            return Association(True, operation);
        return Operator::Infer(operation, knowledge, hypothesis, trace).Simplify();
    }
};

const BinaryOperator& OperatorFactory::SmallerEqual()
{
    static const Logic::SmallerEqual op;
    return op;
}

FoldOperation LesserEqual(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::SmallerEqual(), Tuple(operands));
}

}
