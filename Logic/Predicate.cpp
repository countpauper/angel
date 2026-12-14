#include <algorithm>
#include "Logic/Predicate.h"
#include "Logic/Boolean.h"
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Disjunction.h"
#include "Logic/Trace.h"
#include <cassert>

namespace Angel::Logic
{

Predicate::Predicate(Predicate&& o) :
	id()
{
	std::swap(id, o.id);
	std::swap(arguments, o.arguments);
}

Predicate& Predicate::operator=(const Predicate& o)
{
	id = o.id;
	arguments = o.arguments;
	return *this;
}

Predicate::Predicate(const Id& id, List&& arguments) 
	: id(id)
	, arguments(std::move(arguments))
{
	if (!id)
		throw std::invalid_argument("Predicate identity can not be empty.");
}

Predicate::Predicate(const std::string& tag, List&& arguments) 
	: Predicate(Id(tag), std::move(arguments))
{
}

Predicate::operator bool() const
{
    return bool(id);
}

bool Predicate::operator==(const Predicate& rhs) const
{
	return id == rhs.id && arguments == rhs.arguments;
}

std::size_t Predicate::Valence() const 
{
	return arguments.size();
}

std::size_t Predicate::Hash() const
{
    return id.Hash() ^ arguments.Hash();
}


Expression Predicate::Simplify() const
{
    return *this;   
}

Set Predicate::Assumptions() const
{
	return arguments.Assumptions();
}

Expression Predicate::Matches(const Expression& inferred, const Hypothesis& hypothesis) const
{
	const auto* predicate = inferred.GetIf<Predicate>();
	if (!predicate)
		return False;
	
	if (id != predicate->id) // Variable predicate names not (yet) supported
		return False;
	return arguments.Simplify().Matches(predicate->arguments.Simplify(), hypothesis);
}

Predicate Predicate::Substitute(const Hypothesis& hypothesis) const
{
    return Predicate(id, arguments.Substitute(hypothesis));
}

Expression ExtendResult(Expression&& value, Expression&& current, Hypothesis&& hypothesis)
{
    if (value == False)
        if (current)    
            return std::move(current);
        else
            return std::move(value);  
    return Association{std::move(value), Disjunction({std::move(current), hypothesis.Express()})}.Simplify();
}

Expression Predicate::Infer(const Knowledge& knowledge, const Hypothesis& originalHypothesis, Trace& parentTrace) const
{
	Predicate simple(id, arguments.Substitute(originalHypothesis).Simplify());
	Trace trace(parentTrace, simple);
	Set result;
	auto hypotheses = knowledge.Matches(simple, originalHypothesis, trace);

	for(auto& option: hypotheses)
	{
        auto& association = option.Get<Association>();
        Expression value(association.Left());
        auto conditions = Hypothesis::Antecedent(Expression(association.Right()));
		Expression current = result.Pop(value);
		result.Add(ExtendResult(std::move(value), std::move(current), std::move(conditions)));
	}
	if (result.empty())
		return False;
	if (result.size()==1)
		return *result.begin();
	return Conjunction(Tuple(result)).Simplify();
}

std::ostream& operator<<(std::ostream& os, const Predicate& predicate)
{
	os << predicate.id << "(";
	bool first = true;
	for(const auto& arg: predicate.arguments)
	{
		if (!first)
			os << ",";
		os << arg;
		first = false;
	}
	os << ")";
	return os;
}

}