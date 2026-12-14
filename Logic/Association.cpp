#include "Logic/Association.h"
#include "Logic/Expression.h"
#include <cassert>

namespace Angel::Logic
{

class AssociationOperator : public BinaryOperator
{
public:
    AssociationOperator() : BinaryOperator(L'←')
    {
        unary = nullptr;
        identity = nullptr;
        absorb = nullptr;
        precedence = 0;
        altTag = ":";
        description = "with/if";
    }

    Expression operator()(const Expression& lhs, const Expression& rhs) const override
    {
        return Association(lhs, rhs);
    }

    Tuple operator()(const Tuple& operands) const override
    {
        if (operands.size() != 2)
            throw std::invalid_argument("Association requires two operands");
        return Tuple{(*this)(operands[0], operands[1])};
    }

protected:
    Tuple Fold(const Tuple& operands) const override
    {
        return (*this)(operands);
    }
};

const BinaryOperator& OperatorFactory::Associate()
{
    static const AssociationOperator op;
    return op;
}

const Operator& Association::GetOperator() const
{
    return OperatorFactory::Associate();
}

Association& Association::operator=(const Association& o)
{
    lhs = std::make_unique<Expression>(*o.lhs);
    rhs = std::make_unique<Expression>(*o.rhs);
    return *this;
}

Association& Association::operator=(Association&& o)
{
    lhs.reset();
    rhs.reset();
    std::swap(lhs, o.lhs);
    std::swap(rhs, o.rhs);
    return *this;
}

Expression Association::Simplify() const
{
    auto lhSimple = lhs->Simplify();
    auto rhSimple = rhs->Simplify();
    if (rhSimple.IsComparison() && rhSimple.size()==1)
    {
        rhSimple = rhSimple.Matches(lhSimple, {}).Simplify();
    }
    if (IsClause())
    {
        if (rhSimple == True)
            return lhSimple;
    }

    return Association(std::move(lhSimple), std::move(rhSimple));
}

Association Association::Substitute(const Hypothesis& hypothesis) const
{
    auto lhSubstitute = lhs->Substitute(hypothesis);
    auto rhsSubstitue = rhs->Substitute(hypothesis);
    return Association(lhs->Substitute(hypothesis), rhs->Substitute(hypothesis));
}

Expression Association::Matches(const Expression& expression, const Hypothesis& hypothesis) const
{
    if (const auto* other = expression.GetIf<Association>())
    {
        return Hypothesis{lhs->Matches(other->Left(), hypothesis), rhs->Matches(other->Right(),hypothesis)}.Express();
    }
    else 
    {
        Association substituted = Substitute(hypothesis);
        return substituted.Get(expression);
    }
}

Expression Association::Infer(const class Knowledge& k, const Hypothesis& hypothesis, Trace& trace) const
{
    return Association{
        std::move(*lhs),
        rhs->Infer(k, hypothesis, trace)
    };
}

const_container_iterator Association::begin() const
{
    assert(false); // really iterate over two values?
    return const_container_iterator();
}

const_container_iterator Association::end() const
{
    return const_container_iterator();
}

Expression Association::Get(const Expression& key) const
{
    auto hypothsis = lhs->Matches(key, {}).Simplify();
    if (hypothsis==True)
        return *rhs;
    if (hypothsis==False)
        return hypothsis;
    auto right = *rhs;
    return Association(std::move(right),
        std::move(hypothsis));
}

bool Association::IsClause() const
{
    return Left().Is<Predicate>();
}

std::ostream& operator<<(std::ostream& os, const Association& a)
{
    if (a.IsClause())
        os << a.Left() << std::string(a.GetOperator()) << a.Right();
    else 
        os << a.Left() << ':' << a.Right();
    return os;
}

}