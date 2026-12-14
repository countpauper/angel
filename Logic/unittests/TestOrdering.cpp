#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Trace.h"

namespace Angel::Logic::Test
{

TEST(Ordering, Construction)
{
    EXPECT_THROW(Lesser({}), std::invalid_argument);
    EXPECT_EQ(Expression(L'<', Tuple{Integer(1), Integer(2)}),
        Lesser({Integer(1), Integer(2)}));
    EXPECT_EQ(Expression(L'<', Tuple{Integer(2)}), Lesser({Integer(2)}));
    EXPECT_EQ(Expression(L'≤', Tuple{Integer(1), Integer(2)}), LesserEqual({Integer(1), Integer(2)}));
    EXPECT_EQ(Expression(L'≤', Tuple{Integer(2)}), LesserEqual({Integer(2)}));
    EXPECT_EQ(Expression(L'≥', Tuple{Integer(2), Integer(1)}), GreaterEqual({Integer(2), Integer(1)}));
    EXPECT_EQ(Expression(L'≥', Tuple{Integer(2)}), GreaterEqual({Integer(2)}));
    EXPECT_EQ(Expression(L'>', Tuple{Integer(2)}), Greater({Integer(2)}));
    EXPECT_EQ(FoldOperation(L'≥', Tuple{Integer(2), Integer(1)}), GreaterEqual({Integer(2), Integer(1)}));
    EXPECT_EQ(FoldOperation(L'≤', Tuple{Integer(1), Integer(2)}), LesserEqual({Integer(1), Integer(2)}));
    EXPECT_EQ(FoldOperation(L'>', Tuple{Integer(2), Integer(1)}), Greater({Integer(2), Integer(1)}));
    EXPECT_EQ(LesserEqual({Integer(1)}).size(), 1);
    EXPECT_EQ(Expression(L'>', Tuple{Integer(1), False}),
        Greater({Integer(1), False}));

    EXPECT_TRUE(Lesser({Integer(1), Integer(2)}).GetOperator().IsComparator());
    EXPECT_TRUE(Lesser({Integer(1)}).GetOperator().Unary()->IsComparator());

}

TEST(Ordering, Order)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Equation({Integer(1), Integer(2)})), False);
    EXPECT_EQ(k.Infer(Equation({Integer(1), True})), True);
}

TEST(Ordering, NestedOrderingKeepsGrouping)
{
    const auto inner = Lesser({Integer(1), Integer(2)});
    const auto nested = Lesser({Integer(2), inner});
    ASSERT_EQ(nested.size(), 2);
    EXPECT_EQ(nested.back(), inner);
    EXPECT_EQ(nested.Simplify(), False);
}

TEST(Ordering, Simplify)
{
    EXPECT_EQ(Lesser({Integer(0)}).Simplify(), Lesser({Integer(0)}));
    EXPECT_EQ(Lesser({True, Integer(2)}).Simplify(), True);
    EXPECT_EQ(GreaterEqual({Integer(1), Integer(2)}).Simplify(), False);
    EXPECT_EQ(Lesser({Integer(1), Integer(2), Variable("x")}).Simplify(), Lesser({Integer(2), Variable("x")}));
    EXPECT_EQ(GreaterEqual({Variable("X"), Integer(4), Integer(4)}).Simplify(), GreaterEqual({Variable("X"), Integer(4)}));
    EXPECT_EQ(Lesser({Variable("X"), Integer(4), Integer(3)}).Simplify(), False);
    EXPECT_EQ(Greater({Variable("X"), Integer(9), Integer(1), Variable("Y")}).Simplify(), Greater({Variable("X"), Integer(9), Integer(1), Variable("Y")}));
    EXPECT_EQ(LesserEqual({Integer(0), Integer(1), Variable("X"), Integer(2), Integer(3)}).Simplify(), LesserEqual({Integer(1), Variable("X"), Integer(2)}));

}


TEST(Ordering, MatchUnaryOrderingIsTrueIfMatchIsOrdered)
{
    EXPECT_EQ(LesserEqual({Integer(3)}).Matches(Integer(3), {}).Simplify(), True);
    EXPECT_EQ(Greater({Integer(4)}).Matches(Integer(3), {}).Simplify(), False);
    EXPECT_EQ(LesserEqual({Integer(1)}).Matches(Integer(2), {}).Simplify(), False);
    EXPECT_EQ(Lesser({Integer(-1)}).Matches(Variable("X"), {}).Simplify(), Lesser({Variable("X"), Integer(-1)}));
    EXPECT_EQ(Lesser({Integer(2)}).Matches(Variable("X"), {Equation({Variable("X"), Integer(1)})}).Simplify(),
        Equation({Variable("X"), Integer(1)}));
    EXPECT_EQ(Lesser({Integer(2)}).Matches(Variable("X"), {Equation({Variable("X"), Integer(3)})}).Simplify(), False);
    EXPECT_EQ(Lesser({Integer(2)}).Matches(Variable("X"), {Greater({Variable("X"), Integer(0)})}).Simplify(),
        (Conjunction({Lesser({Variable("X"), Integer(2)}), Greater({Variable("X"), Integer(0)})})));
}


TEST(Ordering, Substitute)
{
	EXPECT_EQ(Lesser({Integer(3), Variable("S")}).Substitute(Hypothesis{Equation({Variable("S"), String("three")})}),
		Lesser({Integer(3), String("three")}));
}

TEST(Ordering, Inference)
{
    Knowledge k { Association(Predicate("cat"), Integer(3)) };
    EXPECT_EQ(k.Infer(Greater({Predicate("cat"), True})), True);
    EXPECT_EQ(k.Infer(Lesser({Predicate("cat"), Integer(4)})), True);
    EXPECT_EQ(k.Infer(Lesser({Integer(4), Predicate("cat")})), False);
}

TEST(Ordering, AssumptionBecomesHypothesisWhenInferred)
{
    Hypothesis hypothesis;
    Knowledge k;
    Trace trace;
    EXPECT_EQ(Lesser({Variable("X"), Integer(2)}).Infer(k, hypothesis, trace),
        Association(True, Lesser({Variable("X"), Integer(2)})));
}

TEST(Ordering, to_string)
{
    EXPECT_EQ(to_string(LesserEqual({Integer(1)})), "≤1");
    EXPECT_EQ(to_string(Lesser({Integer(1)})), "<1");
    EXPECT_EQ(to_string(Lesser({Variable("X"), Integer(3)})), "$X<3");
    EXPECT_EQ(to_string(Greater({Variable("X"), Integer(3)})), "$X>3");
    EXPECT_EQ(to_string(GreaterEqual({Integer(1), Integer(2), Integer(3)})), "1≥2≥3");
}

TEST(Ordering, LesserPreservesDirectionAndSymbolicBounds)
{
    EXPECT_EQ(Lesser({Integer(1), Integer(2)}).Simplify(), True);
    EXPECT_EQ(Lesser({Integer(2), Integer(1)}).Simplify(), False);
    EXPECT_EQ(Lesser({Integer(1), Variable("X"), Integer(4)}).Simplify(),
        Lesser({Integer(1), Variable("X"), Integer(4)}));
    EXPECT_EQ(Lesser({Integer(4), Variable("X"), Integer(1)}).Simplify(), False);
}

TEST(Ordering, MigratedComparisonsRespectBoundaries)
{
    EXPECT_EQ(Greater({Integer(2), Integer(2)}).Simplify(), False);
    EXPECT_EQ(Greater({Integer(3), Integer(2)}).Simplify(), True);
    EXPECT_EQ(Greater({Integer(2), Integer(3)}).Simplify(), False);
    EXPECT_EQ(GreaterEqual({Integer(2), Integer(2)}).Simplify(), True);
    EXPECT_EQ(GreaterEqual({Integer(2), Integer(3)}).Simplify(), False);
    EXPECT_EQ(LesserEqual({Integer(2), Integer(2)}).Simplify(), True);
    EXPECT_EQ(LesserEqual({Integer(3), Integer(2)}).Simplify(), False);
    EXPECT_EQ(Greater({Integer(2)}).Matches(Integer(3), {}).Simplify(), True);
    EXPECT_EQ(GreaterEqual({Integer(2)}).Matches(Integer(2), {}).Simplify(), True);
    EXPECT_EQ(LesserEqual({Integer(2)}).Matches(Integer(3), {}).Simplify(), False);
    EXPECT_EQ(GreaterEqual({Integer(2)}).Matches(Variable("X"), {}).Simplify(),
        GreaterEqual({Variable("X"), Integer(2)}));
    EXPECT_EQ(LesserEqual({Integer(2)}).Matches(Variable("X"), {}).Simplify(),
        LesserEqual({Variable("X"), Integer(2)}));
    EXPECT_EQ(Greater({Integer(2)}).Matches(Variable("X"), {}).Simplify(),
        Greater({Variable("X"), Integer(2)}));
    EXPECT_EQ(Greater({Integer(2)}).Matches(Variable("X"), {Equation({Variable("X"), Integer(1)})}).Simplify(), False);
}

TEST(Ordering, RetainsConstraintsAroundConstantRuns)
{
    EXPECT_EQ(Lesser({Variable("X"), Integer(2), Integer(3), Variable("Y")}).Simplify(),
        Lesser({Variable("X"), Integer(2), Integer(3), Variable("Y")}));
    EXPECT_EQ(GreaterEqual({Variable("X"), Integer(4), Integer(3)}).Simplify(),
        GreaterEqual({Variable("X"), Integer(4)}));
    EXPECT_EQ(LesserEqual({Variable("X"), Integer(2), Integer(2), Variable("Y")}).Simplify(),
        LesserEqual({Variable("X"), Integer(2), Variable("Y")}));
}

}

