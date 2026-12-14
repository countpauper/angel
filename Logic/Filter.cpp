#include "Logic/Internal/Filter.h"
#include "Logic/FoldOperation.h"
#include "Logic/Expression.h"
#include <cassert>

namespace Angel::Logic 
{

Expression Filter::Matches(const Expression& lhs, const Expression& rhs, const Hypothesis& hypothesis) const
{
    auto comparison = lhs.Substitute(hypothesis).Get<FoldOperation>();
    assert(comparison.size() == 1);
    
    comparison.AddAt(comparison.begin(), rhs.Substitute(hypothesis));
    Hypothesis conditions;
    for (auto condition : hypothesis.Visible())
        conditions.Add(std::move(condition));
    conditions.Add(std::move(comparison));
    return conditions.Express();
}



}
