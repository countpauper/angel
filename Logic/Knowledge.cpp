#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Association.h"
#include "Logic/Disjunction.h"
#include "Logic/Trace.h"
#include <variant>
#include <algorithm>
#include <cassert>

namespace Angel::Logic
{

Knowledge::Knowledge() :
	root()
{
    AddDefaults();
}


Knowledge::Knowledge(std::initializer_list<Expression> knowledge)
{
    for(auto item: knowledge)
    {
        Know(std::move(item));
    }
}

size_t Knowledge::Know(Expression&& clause)
{
    if (auto* predicate = clause.GetIf<Predicate>())
    {
        return Know(Association{std::move(*predicate), True});
    }
    else if (auto* association = clause.GetIf<Association>())
    {
        auto it = std::find(root.begin(), root.end(), clause);
        if (it!=root.end())
            return 0;
        if (!association->Left().Is<Predicate>())
        {
            throw std::invalid_argument("Clauses must have a predicate on the left hand side");
        }
        root.emplace_back(std::move(clause));
        return 1;
    }
    else 
    {
        throw std::invalid_argument("Clauses must be an association of a predicate and an optional antecedent");
    }

}

size_t Knowledge::Forget(const Predicate& match)
{
    return std::erase_if(root, [&match](const Expression& item)
    {
        const Association& clause = item.Get<Association>();
        return clause.Left().Matches(match, {}).Simplify() != False;
    });
}

Expression Knowledge::Infer(const Expression& expression) const
{
    Hypothesis hypothesis;
    Trace trace;
    return expression.Infer(*this, hypothesis, trace).Simplify();
}

Bag Knowledge::Matches(const Predicate& query) const
{
    Bag hypotheses;
    std::size_t bestMatch = std::numeric_limits<std::size_t>::max();
    for(const auto& item: root)
    {
        const Association& clause = item.Get<Association>();
        Expression lhs = clause.Left();
        const auto& predicate = lhs.Get<Predicate>();
        auto match = predicate.Matches(query, {});
        if (match.Simplify() == False)
            continue;
        Hypothesis hypothesis = Hypothesis::Antecedent(std::move(match));
        auto assumptions = hypothesis.Assumptions().size();
        if (assumptions > bestMatch)
            continue;
        if (hypothesis.size() < bestMatch)
        {
            bestMatch = assumptions;
            hypotheses = Bag();
        }

        auto valueResult =  clause.Right().Simplify();
        if (valueResult==False)
            continue;
        if (hypothesis.empty())
            hypotheses.emplace_back(std::move(valueResult));
        else
            hypotheses.emplace_back(Association(std::move(valueResult), hypothesis.Express()));
    } 
    return hypotheses;
}

Bag Knowledge::Matches(const Predicate& query, const Hypothesis& parent, Trace& trace) const
{
    auto hypotheses = Matches(query);
    Set queryAssumptions;
    for (auto assumption : query.Assumptions())
    {
        if (const auto* all = assumption.GetIf<All>())
        {
            if (auto variable = all->GetVariable())
                queryAssumptions.Add(Expression(*variable));
        }
        else
            queryAssumptions.Add(std::move(assumption));
    }

    for (auto& option : hypotheses)
    {
        Expression value;
        auto queryHypothesis = parent.Child();
        Hypothesis localHypothesis;
        if (const auto* association = option.GetIf<Association>())
        {
            value = association->Left();
            auto conditions = Hypothesis::Antecedent(Expression(association->Right()));
            for (auto condition : conditions)
            {
                const auto assumptions = condition.Assumptions();
                const bool belongsToQuery = std::ranges::any_of(assumptions,
                    [&queryAssumptions](const Expression& assumption)
                    {
                        return queryAssumptions.Get(assumption) == True;
                    });
                if (belongsToQuery)
                    queryHypothesis.Add(std::move(condition));
                else
                    localHypothesis.Add(std::move(condition));
            }
        }
        else
            value = option;
        auto clauseHypothesis = queryHypothesis.Child();
        for (auto condition : localHypothesis)
            clauseHypothesis.Add(std::move(condition));
        value = value.Infer(*this, clauseHypothesis, trace);
        option = Association(std::move(value), queryHypothesis.Express());
    }
    return hypotheses;
}


Expression Knowledge::Knows(const Expression& e) const
{
    auto found = root.Get(e);
    if (const auto* i = found.GetIf<Integer>())
        return Boolean(*i);
    else 
        return found;

}

const Bag& Knowledge::Root() const
{
    return root;
}

Knowledge& Knowledge::Lock() const
{
    return const_cast<Knowledge&>(*this);
}


void Knowledge::AddDefaults()
{
    Know(Predicate("true"));
    Know(Association(Predicate("false"), False));
}


std::ostream& operator<<(std::ostream& os, const Knowledge& knowledge)
{
    for(const auto& clause: knowledge.Root())
        os << clause << std::endl;
    return os;
}

}