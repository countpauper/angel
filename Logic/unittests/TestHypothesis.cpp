#include <gtest/gtest.h>
#include "Logic/Expression.h"
#include "Logic/Knowledge.h"
#include "Logic/Equation.h"
#include "Logic/Disjunction.h"
#include "Logic/Summation.h"

#include "Logic/Trace.h"
#include <utility>

namespace Angel::Logic::Test
{

TEST(Hypothesis, ConjunctionRoundTrip)
{
    const Expression first = Equation({Variable("X"), Integer(3)});
    const Expression second = Equation({Variable("Y"), Integer(4)});
    const auto hypothesis = Hypothesis::Antecedent(Conjunction({first, second}));
    EXPECT_EQ(hypothesis.size(), 2);
    EXPECT_EQ(Variable("X").Substitute(hypothesis), Integer(3));
    EXPECT_EQ(Variable("Y").Substitute(hypothesis), Integer(4));

    const auto restored = Hypothesis::Antecedent(hypothesis.Express());
    EXPECT_EQ(restored, hypothesis);
    EXPECT_TRUE(Hypothesis::Antecedent(True).empty());
    EXPECT_EQ(Hypothesis{}.Express(), True);
    EXPECT_EQ(Hypothesis::Antecedent(Expression(first)).Express(), first);
}

TEST(Hypothesis, AntecedentPreservesOtherOperations)
{
    const Expression alternative = Disjunction({Equation({Variable("X"), Integer(3)}),
        Equation({Variable("X"), Integer(4)})});
    const auto hypothesis = Hypothesis::Antecedent(Expression(alternative));
    ASSERT_EQ(hypothesis.size(), 1);
    EXPECT_EQ(hypothesis.Express(), alternative);
}

TEST(Hypothesis, ParentFrames)
{
    const Expression first = Equation({Variable("X"), Integer(3)});
    const Expression second = Equation({Variable("Y"), Integer(4)});
    const Hypothesis root{first};
    const auto child = root.Child({second});

    EXPECT_EQ(child.Parent(), &root);
    EXPECT_EQ(child.Local(), Set({second}));
    EXPECT_EQ(child.Express(), second);
    EXPECT_EQ(child.Visible(), Set({first, second}));
    EXPECT_EQ(Hypothesis::Antecedent(child.ExpressVisible()).Local(), child.Visible());
}

template<typename T>
concept CanCreateChild = requires(T&& parent)
{
    std::forward<T>(parent).Child();
};

TEST(Hypothesis, NestedFramesRequireNamedParents)
{
    static_assert(CanCreateChild<const Hypothesis&>);
    static_assert(!CanCreateChild<Hypothesis>);
    static_assert(!CanCreateChild<const Hypothesis>);

    const Expression condition = Equation({Variable("X"), Integer(3)});
    const Hypothesis root{condition};
    const auto child = root.Child();
    const auto grandchild = child.Child();

    EXPECT_EQ(grandchild.Parent(), &child);
    EXPECT_EQ(grandchild.Visible(), Set({condition}));
}

TEST(Hypothesis, SiblingConditionsAreIndependent)
{
    const Expression first = Equation({Variable("X"), Integer(3)});
    const Expression second = Equation({Variable("Y"), Integer(4)});
    const Hypothesis root{first};
    auto left = root.Child();
    const auto right = root.Child();
    left.Add(Expression(second));

    EXPECT_EQ(left.Visible(), Set({first, second}));
    EXPECT_EQ(right.Visible(), Set({first}));
    EXPECT_EQ(root.Local(), Set({first}));
}

TEST(Hypothesis, VisibleConditionsRetainConflicts)
{
    const Expression first = Equation({Variable("X"), Integer(3)});
    const Expression second = Equation({Variable("X"), Integer(4)});
    const Hypothesis root{first};
    const auto child = root.Child({first, second});

    EXPECT_EQ(child.Visible(), Set({first, second}));
}

TEST(Hypothesis, VariableLookupUsesNearestFrame)
{
    const Hypothesis root{
        Equation({Variable("X"), Integer(3)}),
        Equation({Variable("Y"), Summation({Variable("X"), Integer(1)})})};
    const auto child = root.Child({Equation({Variable("X"), Integer(4)})});
    Knowledge knowledge;
    Trace trace;

    EXPECT_EQ(Variable("X").Substitute(child), Integer(4));
    EXPECT_EQ(Variable("Y").Infer(knowledge, child, trace).Simplify(), Integer(4));
    EXPECT_EQ(Variable("X").Substitute(root), Integer(3));
}

TEST(Hypothesis, MatchingUsesInheritedBindings)
{
    const Hypothesis root{Equation({Variable("X"), Integer(3)})};
    const auto child = root.Child();

    EXPECT_EQ(List({Variable("X")}).Matches(List({Integer(3)}), child).Simplify(), True);
    EXPECT_EQ(List({Variable("X")}).Matches(List({Integer(4)}), child).Simplify(), False);
}

TEST(Hypothesis, MatchingPreservesInheritedOrderingConstraints)
{
    const Hypothesis root{Greater({Variable("X"), Integer(0)})};
    const auto child = root.Child();

    auto match = Lesser({Integer(2)}).Matches(Variable("X"), child).Simplify();
    EXPECT_EQ(Hypothesis::Antecedent(std::move(match)).Local(),
        Set({Lesser({Variable("X"), Integer(2)}), Greater({Variable("X"), Integer(0)})}));
}

TEST(Hypothesis, NestedInferenceRetainsCallerConditions)
{
    const Hypothesis root{Equation({Variable("Outer"), Integer(3)})};
    const auto child = root.Child();
    Knowledge knowledge{
        Association(Predicate("outer"), Predicate("inner", {Variable("Outer")})),
        Association(Predicate("inner", {Variable("Inner")}),
            Summation({Variable("Inner"), Integer(2)}))};
    Trace trace;

    EXPECT_EQ(Predicate("outer").Infer(knowledge, child, trace).Simplify(), Integer(5));
}

TEST(Hypothesis, QueryFrameOmitsClauseBindings)
{
    Knowledge knowledge{
        Association(Predicate("pair", {Variable("Local"), Id("fixed")}),
            Summation({Variable("Local"), Integer(1)}))};

    EXPECT_EQ(knowledge.Infer(Predicate("pair", {Integer(2), Variable("Query")})),
        Association(Integer(3), Equation({Variable("Query"), Id("fixed")})));
}

TEST(Hypothesis, MatchingSeparatesQueryAndClauseFrames)
{
    const Expression callerBinding = Equation({Variable("Caller"), Integer(7)});
    const Expression queryBinding = Equation({Variable("Query"), Id("fixed")});
    const Expression localBinding = Equation({Variable("Local"), Integer(2)});
    const Hypothesis caller{callerBinding};
    bool called = false;
    Knowledge knowledge{
        Association(Predicate("pair", {Variable("Local"), Id("fixed")}),
            Function([&](const Knowledge&, const Hypothesis& conditions, Trace&)
            {
                called = true;
                EXPECT_EQ(conditions.Local(), Set({localBinding}));
                EXPECT_EQ(conditions.Parent()->Local(), Set({queryBinding}));
                EXPECT_EQ(conditions.Parent()->Parent(), &caller);
                return True;
            }, "Check match scopes"))};
    Trace trace;

    EXPECT_EQ(Predicate("pair", {Integer(2), Variable("Query")}).Infer(knowledge, caller, trace),
        Association(True, queryBinding));
    EXPECT_TRUE(called);
}

TEST(Hypothesis, AlternativesKeepTheirOwnQueryBindings)
{
    Knowledge knowledge{
        Association(Predicate("value", {Integer(1)}), Integer(10)),
        Association(Predicate("value", {Integer(2)}), Integer(20))};
    auto result = knowledge.Infer(Predicate("value", {Variable("Query")}));

    EXPECT_EQ(Hypothesis::Antecedent(std::move(result)).Local(), Set({
        Association(Integer(10), Equation({Variable("Query"), Integer(1)})),
        Association(Integer(20), Equation({Variable("Query"), Integer(2)}))}));
}

}
