#include "Logic/Lesser.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Internal/Filter.h"

namespace Angel::Logic
{

class IfSmaller : public Filter
{
public:
    IfSmaller() : Filter(L'<')
    {
        precedence = 5;
        description = "if smaller";
    }

    Expression operator()(const Expression& operand) const override
    {
        return Lesser({operand});
    }
};

const NewUnaryOperator& OperatorFactory::IfSmaller()
{
    static const Logic::IfSmaller op;
    return op;
}

class Smaller : public NonCommutativeOrdering
{
public:
    Smaller() : NonCommutativeOrdering(L'<', true, true)
    {
        unary = &OperatorFactory::IfSmaller();
        precedence = 10;
        description = "lesser";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        return Boolean(lhs < rhs);
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        if (!operation.Assumptions().empty())
            return Association(True, operation);
        return NewOperator::Infer(operation, knowledge, hypothesis, trace).Simplify();
    }
};

const NewBinaryOperator& OperatorFactory::Smaller()
{
    static const Logic::Smaller op;
    return op;
}

FoldOperation Lesser(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Smaller(), Tuple(operands));
}

}
