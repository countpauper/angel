#include "Logic/Internal/FoldStrategies.h"
#include "Logic/Expression.h"
#include <cassert>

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


// Transpose attempts to move operations on variables to inverse operations on constants
// TODO It only supports FoldOperation 
void Transpose(Tuple& operands)
{
    for(auto& operand: operands)
    {
        if (auto operation = operand.template GetIf<FoldOperation>())
        {
            auto assumptions = operand.Assumptions();
            if (assumptions.size()==0)
                continue;
            assert(assumptions.size()==1);  // not sure what to do with multiple assumptions yet
            Variable subst("___");  // TODO: truely unique (illegal char/anonymous)?
            if ( auto inversion = operation->Solve(*assumptions.begin(), subst))
            {
                for (auto&& subsituteOperand: operands)
                {
                    if (&subsituteOperand == &operand) 
                    {
                        subsituteOperand = *assumptions.begin();
                    }
                    else 
                    {
                        subsituteOperand = inversion.Substitute(Hypothesis{Equation({subst, subsituteOperand})}).Simplify();
                    }
                }
            }
        }
    }
}

Tuple NonCommutativeOrdering::Fold(const Tuple& operands) const
{
    Tuple result;
    auto first = operands.end();
    auto last = operands.end();
    auto previous = operands.end();
    for (auto it = operands.begin(); it != operands.end(); ++it)
    {
        if (it->IsConstant())
        {
            if (previous != operands.end() && (*this)(*previous, *it) == False)
                return Tuple({False});
            previous = it;
            if (first == operands.end())
                first = it;
            last = it;
        }
        else
        {
            if (first != operands.end())
            {
                if (!result.empty())
                    result.Add(Expression(*first));
                if (result.empty() || *first != *last)
                    result.Add(Expression(*last));
                first = operands.end();
            }
            result.Add(Expression(*it));
        }
    }
    if (result.empty())
        return Tuple({True});
    if (first != operands.end())
        result.Add(Expression(*first));
    Transpose(result);
    return result;
}

Tuple CommutativeOrdering::Fold(const Tuple& operands) const
{
    Tuple result;
    Tuple::const_iterator last_constant = operands.end();
    bool lastConstantAdded = false;
    for(auto rhs = operands.begin(); rhs != operands.end(); ++rhs)
    {
        if (rhs->IsConstant())
        {
            
            if (last_constant == operands.end())
            {
                last_constant = rhs;
                lastConstantAdded = false;
            }
            else
            {
                auto truth = (*this)(*last_constant, *rhs);
                if (truth == False)
                    return Tuple({truth});
                last_constant = rhs;
                lastConstantAdded = false;
            }
        }
        else
        {   
            if (last_constant!=operands.end() && !lastConstantAdded)
            {
                result.Add(std::move(Expression(*last_constant)));
                lastConstantAdded = true;
            }
            result.AddAt(result.begin(), Expression(*rhs));

        }
    }
    if (result.empty())
        return Tuple({True});   // all in order and all constant
    else if (last_constant != operands.end() && !lastConstantAdded)
        result.Add(std::move(Expression(*last_constant)));
    Transpose(result);
    return result;
}

}