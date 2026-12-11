#include "Logic/Greater.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Internal/Filter.h"

namespace Angel::Logic
{

class IfGreater : public Filter
{
public:
    IfGreater() : Filter(L'>')
    {
        precedence = 5;
        description = "if greater";
    }

    Expression operator()(const Expression& operand) const override
    {
        return Greater({operand});
    }
};

const NewUnaryOperator& OperatorFactory::IfGreater()
{
    static const Logic::IfGreater op;
    return op;
}

class Bigger : public NonCommutativeOrdering
{
public:
    Bigger() : NonCommutativeOrdering(L'>', true, true)
    {
        unary = &OperatorFactory::IfGreater();
        precedence = 10;
        description = "greater";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        return Boolean(lhs > rhs);
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        if (!operation.Assumptions().empty())
            return Association(True, operation);
        return NewOperator::Infer(operation, knowledge, hypothesis, trace).Simplify();
    }
};

const NewBinaryOperator& OperatorFactory::Greater()
{
    static const Logic::Bigger op;
    return op;
}

FoldOperation Greater(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Greater(), Tuple(operands));
}

}
