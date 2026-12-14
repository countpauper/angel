#include "Logic/Expression.h"

namespace Angel::Logic
{

Expression::Expression(wchar_t tag, Expression&& operand)
{
    if (tag == L'∀')
        emplace<Container>(All(std::move(operand)));
    else if (tag == L'$')
        emplace<Variable>(std::move(operand));
    else
        emplace<FoldOperation>(tag, std::move(operand));
}

Expression::Expression(wchar_t tag, Tuple&& operands)
{
    if (tag == L'←')
    {
        if (operands.size() != 2)
            throw std::invalid_argument("Association requires two operands");
        emplace<Container>(Association(std::move(operands[0]), std::move(operands[1])));
    }
    else
        emplace<FoldOperation>(tag, std::move(operands));
}

}
