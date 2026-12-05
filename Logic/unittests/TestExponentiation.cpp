#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Exponentiation.h"
#include "Logic/Expression.h"
#include <cmath>

namespace Angel::Logic::Test
{

TEST(Exponentiation, Construction)
{
    EXPECT_EQ(Exponentiation({Integer(3)}), Exponentiation({Integer(3)}));
    EXPECT_NE(Exponentiation({Integer(3)}), Exponentiation({Integer(3), Integer(2)}));
    EXPECT_EQ(FoldOperation(L'↑', Tuple{Integer(-2), Integer(-1)}), (Exponentiation({Integer(-2), Integer(-1)})));   
}

TEST(Exponentiation, Exponentiations)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Exponentiation({Real(2)})), Real(std::exp(2)));
    EXPECT_EQ(k.Infer(Exponentiation({Integer(3)})), Integer(8));
    EXPECT_EQ(k.Infer(Exponentiation({Integer(2), Integer(3)})), Integer(8));
    EXPECT_EQ(k.Infer(Exponentiation({Integer(2), Integer(-3)})), Real(1.0/8.0));
    EXPECT_DOUBLE_EQ(double(k.Infer(Exponentiation({Integer(-256), Integer(11)})).Get<Real>()), -3.09485009821345e26);
    EXPECT_EQ(k.Infer(Exponentiation({True, Integer(2)})), Integer(1));
    // exponentiations is right associative

    // TODO: identities are not that simple. For multiplication (0) if any operator is the identity then the result is 
    // for exponentiation is not commutative. If the left hand side of the operation is identity (1) then the right hand (chain) no longer matters
    // at the same time exponentation is right associative so it starts from the back and a bunch of operations are done only to find out they were wasted and it's 1
    // so: 
    // 1) at the transitive property to operators and base the identity on that. If it is then just return the identit, if it isn't look at the associative 
    // 2) for NOT transitive and right associative, scan forwards first and if it's found, truncate the list (or anyway scan backwards)
    EXPECT_EQ(k.Infer(Exponentiation({Integer(3), Integer(2), Integer(1), Integer(2)})), Integer(9));
    EXPECT_EQ(k.Infer(Exponentiation({Integer(2), Exponentiation({Integer(2), Integer(2)})})), Integer(16));
}

TEST(Exponentiation, Simplify)
{
    EXPECT_EQ((Exponentiation({Integer(-3), Integer(3)})).Simplify(), 
        Integer(-27));
    EXPECT_EQ((Exponentiation({Integer(2), All(List{Integer(2), Integer(3)})})).Simplify(), 
        Integer(256));
    EXPECT_EQ(Exponentiation({Variable("X"), Integer(2)}).Simplify(),
        Exponentiation({Variable("X"), Integer(2)}));
}

TEST(Exponentiation, Substitute)
{
	EXPECT_EQ((Exponentiation({Integer(-2), Variable("I")}).Substitute(Hypothesis{Equal{Variable("I"), Integer(3)}})),
		(Exponentiation({Integer(-2), Integer(3)})));
}

TEST(Exponentiation, Match)
{
	EXPECT_EQ((Exponentiation({Integer(2), Integer(2)}).Matches(Integer(4), {})).Simplify(), True);
	EXPECT_EQ((Exponentiation({Variable("Three"), Integer(2)}).Matches(Integer(9), {Equal{Variable("Three"), Integer(3)}})).Simplify(), True);
}

TEST(Exponentiation, MatchArgument)
{
	EXPECT_EQ(Predicate("pow", {Exponentiation({Integer(2), Integer(2)})}).Matches(
                Predicate("pow", {Integer(4)}),{}).Simplify(), True);
	EXPECT_EQ(Predicate("pow", {Integer(-4)}).Matches(
                Predicate("pow", {Exponentiation({Integer(-4), True})}), {}).Simplify(), True);
}

TEST(Exponentiation, Inference)
{
    Knowledge k { Association(Predicate("cat"), Integer(2)) };
    EXPECT_EQ(k.Infer(Exponentiation({Integer(4), Predicate("cat")})), Integer(16));
}

TEST(Exponentiation, DISABLED_Solve)
{
    // Y = 2 ↑ X => X = 2 ↓ Y 
    EXPECT_EQ(Exponentiation({Integer(2), Variable("X")}).Solve(Variable("X"), Variable("Y")), 
        Logarithm({Integer(2),  Variable("Y")}));

    // Y = X ↑ 2 => X = Y ↑ (1/2) TODO or -sqrt(Y)
    EXPECT_EQ(Exponentiation({Variable("X"), Integer(2)}).Solve(Variable("X"), Variable("Y")), 
        Exponentiation({Variable("Y"), Division({Integer(1), Integer(2)})}));
}


TEST(Exponentiation, to_string)
{
    EXPECT_EQ(to_string(Exponentiation({Integer(-3)})), "e↑-3");
    EXPECT_EQ(to_string(Exponentiation({Integer(2)})), "e²");
    EXPECT_EQ(to_string(Exponentiation({Integer(-2), Integer(2)})), "(-2)²");
    EXPECT_EQ(to_string(Exponentiation({Integer(-3), Integer(2), Integer(3)})), "((-3)²)³");
    EXPECT_EQ(to_string(Exponentiation({Integer(2), Real(0.5)})), "√2");
    EXPECT_EQ(to_string(Exponentiation({Integer(-2), Real(0.5)})), "√(-2)");
    EXPECT_EQ(to_string(Exponentiation({Integer(-2), Integer(-3), Real(0.5)})), "√(-2↑-3)");
    EXPECT_EQ(to_string(Exponentiation({Integer(2), Integer(-3)})), "2↑-3");
    EXPECT_EQ(to_string(Exponentiation({Summation({Real(2.1), Integer(-3)}), Real(0.2)})), "(2.1-3)↑0.2");
}

}

