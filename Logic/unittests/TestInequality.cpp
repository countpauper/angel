#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Trace.h"

namespace Angel::Logic::Test
{

TEST(Inequality, Construction)
{
    EXPECT_EQ(Inequality({Integer(1)}).size(), 1);
    EXPECT_EQ(Inequality({Integer(3)}), Inequality({Integer(3)}));
    EXPECT_NE(Inequality({Integer(3)}), Inequality({Integer(3), Integer(2)}));
    EXPECT_EQ(Expression(OldFilter(L'≠'), {Integer(1)}), Inequality({Integer(1)}));

    EXPECT_EQ(Expression(Order(L'≠'), {Integer(1), Integer(2)}),
        Inequality({Integer(1), Integer(2)}));
    EXPECT_EQ(FoldOperation(L'≠', Tuple{Integer(1), Integer(2)}),
        Inequality({Integer(1), Integer(2)}));
    EXPECT_TRUE(Inequality({Integer(1), Integer(2)}).GetOperator().IsComparator());
    EXPECT_FALSE(Inequality({Integer(1), Integer(2)}).GetOperator().IsMultiary());
    EXPECT_TRUE(Inequality({Integer(1)}).GetOperator().Unary()->IsComparator());
}

TEST(Inequality, Simplify)
{
    EXPECT_EQ(Inequality({Id("cat")}).Simplify(), Inequality({Id("cat")}));
    EXPECT_EQ(Inequality({Integer(3), Integer(3)}).Simplify(), False);
    EXPECT_EQ(Inequality({Integer(3), Integer(4)}).Simplify(), True);
    EXPECT_EQ(Inequality({Variable("X"), Integer(3)}).Simplify(),
        Inequality({Variable("X"), Integer(3)}));
}

TEST(Inequality, MutualInequality)
{
    // 3 == 3, inequality is a conjunction of inequality of all operands
    // TODO for now this is not implemented, instead the Inequality construction fails because it's not a multiary operator yet, so it needs 2 operands (or 1 for the unary filter )
    //EXPECT_EQ(Inequality({Integer(3), Integer(4), Integer(3)}).Simplify(), False);
    EXPECT_THROW(Inequality({Integer(3), Integer(4), Integer(3)}).Simplify(), std::invalid_argument);
}

TEST(Inequality, MatchFilter)
{
    EXPECT_EQ(Inequality({Integer(3)}).Matches(Integer(3), {}).Simplify(), False);
    EXPECT_EQ(Inequality({Integer(1)}).Matches(Integer(2), {}).Simplify(), True);
    EXPECT_EQ(Inequality({Integer(-1)}).Matches(Variable("X"), {}).Simplify(),
        Inequality({Variable("X"), Integer(-1)}));
    EXPECT_EQ(Inequality({Integer(-1)}).Matches(Variable("X"),
        {Equation({Variable("X"), Integer(-1)})}).Simplify(), False);
}

TEST(Inequality, Substitute)
{
    EXPECT_EQ(Inequality({Integer(3), Variable("S")}).Substitute(
        Hypothesis{Equation({Variable("S"), String("three")})}),
        Inequality({Integer(3), String("three")}));
}

TEST(Inequality, Inference)
{
    Knowledge knowledge{Association(Predicate("cat"), Integer(3))};
    EXPECT_EQ(knowledge.Infer(Inequality({Integer(1), Integer(2)})), True);
    EXPECT_EQ(knowledge.Infer(Inequality({Integer(1), Integer(1)})), False);
    EXPECT_EQ(knowledge.Infer(Inequality({Integer(1), True})), False);
    EXPECT_EQ(knowledge.Infer(Inequality({Predicate("cat"), Integer(2)})), True);
    EXPECT_EQ(knowledge.Infer(Inequality({Predicate("cat"), Integer(3)})), False);
}

TEST(Inequality, AssumptionBecomesHypothesisWhenInferred)
{
    Hypothesis hypothesis;
    Knowledge knowledge;
    Trace trace;
    EXPECT_EQ(Inequality({Variable("X"), Integer(2)}).Infer(knowledge, hypothesis, trace),
        Association(True, Inequality({Variable("X"), Integer(2)})));
}

TEST(Inequality, to_string)
{
    EXPECT_EQ(to_string(Inequality({Integer(1)})), "≠1");
    EXPECT_EQ(to_string(Inequality({Variable("X"), False})), "$X≠false");
}

}
