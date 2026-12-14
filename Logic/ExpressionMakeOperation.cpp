#include "Logic/Expression.h"

namespace Angel::Logic
{

Expression::Expression(wchar_t tag, Expression&& operand)
{
    if (tag == L'∀')
        emplace<Container>(All(std::move(operand)));
    else if (tag == L'$')
        emplace<Operation>(Variable(std::move(operand)));
    else
        emplace<FoldOperation>(tag, std::move(operand));
}

Expression::Expression(wchar_t tag, Tuple&& operands)
    : ExpressionVariant(FoldOperation(tag, std::move(operands)))
{
}

}
