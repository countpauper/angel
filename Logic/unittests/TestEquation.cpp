#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Trace.h"

namespace Angel::Logic::Test
{

TEST(Equal, Construction)
{
    EXPECT_THROW(Equation({}), std::invalid_argument);
    EXPECT_EQ(Equation({Integer(1)}).size(), 1);
    EXPECT_EQ(Equation({Integer(3)}), Equation({Integer(3)}));
    EXPECT_NE(Equation({Integer(3)}), Equation({Integer(3), Integer(2)}));
    EXPECT_EQ(Equation({Integer(1), Equation({Integer(2), Integer(3)})}).size(), 3);   // flatten same operator 
    EXPECT_EQ(FoldOperation(L'=', Tuple{Integer(-2), Integer(-1)}), Equation({Integer(-2), Integer(-1)}));   

    EXPECT_TRUE(Equation({Integer(1), Integer(2)}).GetOperator().IsComparator());
    EXPECT_TRUE(Equation({Integer(1)}).GetOperator().Unary()->IsComparator());
}

TEST(Equal, Simplify)
{
    EXPECT_EQ((Equation({Id("cat")})).Simplify(), (Equation({Id("cat")})));
    EXPECT_EQ((Equation({False, True})).Simplify(), False);
    EXPECT_EQ((Equation({Integer(3), Integer(3)})).Simplify(), True);
    EXPECT_EQ((Equation({Variable("y"), Integer(3), Integer(3)})).Simplify(), (Equation({Variable("y"), Integer(3)})));
    EXPECT_EQ((Equation({Integer(1), Variable("n"), Integer(2)})).Simplify(), False);
    EXPECT_EQ((Equation({Id("cat"), Id("cat"), Variable("CAT")})).Simplify(),(Equation({Variable("CAT"), Id("cat")})));
}

TEST(Equal, Equals)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Equation({Integer(1), Integer(2)})), False);
    EXPECT_EQ(k.Infer(Equation({Integer(1), True})), True);
}

TEST(Equal, Nest)
{
    EXPECT_EQ((Equation({Integer(1), Equation({Integer(2)})})), 
        (Equation({Integer(1), Integer(2)})));
}

TEST(Equal, MatchEqualIsTheSameAsMatchExpression)
{
    EXPECT_EQ((Equation({Integer(3)})).Matches(Integer(3), {}).Simplify(), True);
    EXPECT_EQ((Equation({Integer(1)})).Matches(Integer(2), {}).Simplify(), False);
    EXPECT_EQ((Equation({Integer(-1)})).Matches(Variable("X"), {}).Simplify(), (Equation({Variable("X"), Integer(-1)})));
    EXPECT_EQ((Equation({Integer(-1)})).Matches(Variable("X"), {Equation({Variable("X"), Integer(2)})}).Simplify(), 
        False);
}


TEST(Equal, Substitute)
{
	EXPECT_EQ((Equation({Integer(3), Variable("S")})).Substitute(Hypothesis{Equation({Variable("S"), String("three")})}),
		(Equation({Integer(3), String("three")})));
}

TEST(Equal, Inference)
{
    Knowledge k { Predicate("cat") };
    EXPECT_EQ(k.Infer(Equation({Predicate("cat"), True})), True);
}

TEST(Equal, AssumptionBecomesHypothesisWhenInferred)
{
    Hypothesis hypothesis;
    Knowledge k;
    Trace trace;
    EXPECT_EQ((Equation({Variable("X"), Integer(2)})).Infer(k, hypothesis, trace), 
        Equation({Variable("X"), Integer(2)}));
}

TEST(Equal, to_string)
{
    EXPECT_EQ(to_string(Equation({Integer(1)})), "=1");
    EXPECT_EQ(to_string(Equation({Variable("X"), False})), "$X=false");
}

}

