#include "Logic/Item.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{

class ItemOperator : public NewBinaryOperator
{
public:
    ItemOperator() : NewBinaryOperator(L'.', true)
    {
        unary = nullptr;
        identity = nullptr;
        absorb = nullptr;
        precedence = 95;
        description = "item";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        if (const auto* container = lhs.GetIf<Container>())
            return container->GetItem(rhs);
        return Item(lhs, rhs);
    }

    Expression Infer(const FoldOperation& operation, const Knowledge& knowledge,
        const Hypothesis& hypothesis, Trace& trace) const override
    {
        Tuple operands;
        operands.reserve(operation.size());
        for (const auto& operand : operation)
            operands.push_back(operand.Infer(knowledge, hypothesis, trace));
        return FoldOperation(*this, std::move(operands));
    }

protected:
    Tuple Fold(const Tuple& operands) const override
    {
        Expression result = operands.front();
        auto it = operands.begin() + 1;
        for (; it != operands.end(); ++it)
        {
            if (!result.GetIf<Container>())
                break;
            result = (*this)(result, *it);
        }
        Tuple remaining;
        remaining.reserve(1 + std::distance(it, operands.end()));
        remaining.push_back(std::move(result));
        remaining.insert(remaining.end(), it, operands.end());
        return remaining;
    }
};

const NewBinaryOperator& OperatorFactory::Item()
{
    static const ItemOperator op;
    return op;
}

FoldOperation Item(Expression lhs, Expression rhs)
{
    return FoldOperation(OperatorFactory::Item(), Tuple{std::move(lhs), std::move(rhs)});
}

FoldOperation Item(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Item(), operands);
}

}
