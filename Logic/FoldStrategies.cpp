#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Expression.h"

namespace Angel::Logic
{

Tuple CommutativeLeft::Fold(const Tuple& operands) const 
{
    Tuple result;
    Expression constant;
    for(const auto &rhs: operands)
    {
        if (rhs.IsConstant())
        {
            if (constant) 
                constant = (*this)(constant, rhs);
            else 
                constant = rhs;

            if (absorb && *absorb == constant)
                return Tuple({constant});
            if (!result.empty() && identity && *identity == constant)
                constant = Expression();
        }
        else 
        {
            result.Add(std::move(Expression(rhs)));
        }
    }
    if (constant) 
        result.Add(std::move(constant));
    else if (result.empty() && identity)
        result.Add(std::move(Expression(*identity)));

    return result;
}

Tuple NonCommutativeRight::Fold(const Tuple& operands) const 
{
    Tuple result;
    Expression constant;
    for(const auto &lhs: std::ranges::reverse_view(operands))
    {
        if (lhs.IsConstant())
        {
            if (constant) 
                constant = (*this)(lhs, constant);
            else 
                constant = lhs;

            if (absorb && *absorb == constant)
                return Tuple({constant});
            if (identity && *identity == constant)
                constant = Expression();
        }
        else 
        {
            result.AddAt(result.begin(), std::move(constant));
            constant = Expression();
            result.AddAt(result.begin(), std::move(Expression(lhs)));
        }
    }
    if (constant) 
        result.AddAt(result.begin(), std::move(constant));
    else if (result.empty() && identity)
        result.Add(std::move(Expression(*identity)));

    return result;
}

Tuple InvertSubsequentLeft::Fold(const Tuple& operands) const 
{
    assert(inverseLeft);    // LeftFoldInvert must have an inverse operator

    Tuple result;
    Expression constant;
    for(const auto &rhs: operands)
    {
        if (rhs.IsConstant())
        {
            if (constant) 
            {
                if (result.empty())
                    constant = (*this)(constant, rhs);
                else 
                    constant = (*inverseLeft)(constant, rhs);
            }
            else 
            {
                constant = rhs;
            }

            if (absorb && *absorb == constant)
                return Tuple({constant});

            if (identity && *identity == constant)
                constant = Expression();
        }
        else 
        {
            if (constant)
                result.Add(std::move(constant));
            result.Add(Expression(rhs));
        }
    }
    if (constant) 
        result.Add(std::move(constant));
    else if (result.empty() && identity)
        result.Add(std::move(Expression(*identity)));

    return result;
}


}