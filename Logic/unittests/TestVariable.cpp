#include "Logic/Knowledge.h"
#include "Logic/Variable.h"
#include "Logic/Expression.h"
#include "Logic/Trace.h"
#include <gtest/gtest.h>

namespace Angel::Logic::Test
{

TEST(Variable, Construction)
{
    EXPECT_FALSE(Variable(""));
    EXPECT_TRUE(Variable("Test"));
	EXPECT_EQ(Variable("Test"), Variable("Test"));
	EXPECT_NE(Variable("Test"), Variable("Icle"));
    EXPECT_EQ(Variable(Expression(Id("Test"))), Variable("Test"));
	EXPECT_EQ(Expression(L'$', Id("Test")), Variable("Test"));
    EXPECT_EQ(Expression(L'$', Variable("Name")), Variable(Expression(Variable("Name"))));
	static_assert(sizeof(Variable)<=24);
}

TEST(Variable, ExpressionAlternative)
{
    Expression expression = Variable("Test");
    ASSERT_TRUE(std::holds_alternative<Variable>(expression));
    ASSERT_NE(expression.GetIf<Variable>(), nullptr);
    EXPECT_EQ(expression.Get<Variable>(), Variable("Test"));
    EXPECT_TRUE(expression.Is<Variable>());
    EXPECT_EQ(expression.AlternativeTypeId(), typeid(Variable));
    EXPECT_EQ(expression.size(), 1);
    EXPECT_EQ(expression.Summary(), "value of with 1 term");

    const Expression byTag(L'$', Id("Test"));
    ASSERT_TRUE(std::holds_alternative<Variable>(byTag));
    ASSERT_NE(byTag.GetIf<Variable>(), nullptr);
    EXPECT_EQ(byTag.Get<Variable>(), Variable("Test"));
}

TEST(Variable, Operator)
{
    const Variable variable("Test");
    const auto& op = variable.GetOperator();
    EXPECT_EQ(std::string(op), "$");
    EXPECT_TRUE(op.IsUnary());
    EXPECT_EQ(op.Precedence(), Variable::ope.Precedence());
    EXPECT_EQ(&op, &Variable("Other").GetOperator());
    const auto* unary = dynamic_cast<const NewUnaryOperator*>(&op);
    ASSERT_NE(unary, nullptr);
    EXPECT_EQ((*unary)(Id("Name")), Variable("Name"));
}

TEST(Variable, IsAnAssumption)
{
	EXPECT_EQ(Variable("T").Assumptions(), (Set{Variable("T")}));
	EXPECT_FALSE(Expression(Variable("T")).IsConstant());
}

TEST(Variable, Query)
{
	Knowledge k;
	Trace trace;
	EXPECT_EQ(k.Infer(Variable("Test")), Variable("Test"));
	EXPECT_EQ(k.Infer(Variable("")), Variable(""));
	Hypothesis subs{Equation({Variable("Test"), Integer(4)})};
	EXPECT_EQ(Variable("Test").Infer(k, subs, trace), Integer(4));
}

TEST(Variable, MatchingHypothesis)
{
	EXPECT_EQ(Variable("X").Matches(Integer(1), {}), (Equation({Integer(1), Variable("X")})));
	EXPECT_EQ(Expression(Integer("2")).Matches(Variable("Y"), {}), (Equation({Variable("Y"), Integer(2)})));
}

TEST(Variable, MatchingSubstitution)
{
	Hypothesis substituted {Equation({Variable("Y"),Integer(2)})};
	EXPECT_EQ(Variable("Y").Matches(Integer(1), substituted), False );
	EXPECT_EQ(Variable("Y").Matches(Integer(2), substituted), True );
}

TEST(Variable, Substitute)
{
	EXPECT_EQ(Variable("B").Substitute(Hypothesis{
			Equation({Variable("A"), Integer(3)}),
			Equation({Variable("B"), Integer(2)})
		}),
		Integer(2));

	EXPECT_EQ(Variable("T").Substitute(Hypothesis{
			Equation({Variable("T"), List{Integer(-1), Integer(3)}})}),
			(List{Integer(-1), Integer(3)}));
	
	EXPECT_EQ(Variable("A").Substitute(Hypothesis{Equation({Variable("B"), Integer(2)})}),
		Variable("A"));
}

TEST(Variable, MatchAnonymous)
{
	EXPECT_EQ(Variable("").Matches(Integer(1), {}), True);
}

TEST(Variable, Hypothesis)
{
	Knowledge k{
		Predicate("cat", { Id("ginny")}) 
	};
	EXPECT_EQ(k.Infer(Predicate("cat", { Variable("C")})), (Association{
		True,
		Equation({Variable("C"), Id("ginny")})
	}));
}

TEST(Variable, InferValue)
{
	Knowledge k;
	Trace trace;
	Hypothesis subs {Equation({Variable("X"),Integer(24)}),
						Equation({Integer(25), Variable("Y")})};
	EXPECT_EQ(Variable("X").Infer(k, subs, trace), Integer(24));	
	EXPECT_EQ(Variable("Y").Infer(k, subs, trace), Integer(25));	
}

TEST(Variable, InferVariable)
{
	Knowledge k;
	Trace trace;
	Hypothesis subs {Equation({Variable("X"),Integer(2)})};
	EXPECT_EQ(Variable("Y").Infer(k, subs, trace), Variable("Y"));	
	EXPECT_EQ(Variable("").Infer(k, subs, trace), Variable(""));	
}

TEST(Variable, InequalityIsNotAValueBinding)
{
    Knowledge k;
    Trace trace;
    Hypothesis bounds{Lesser({Variable("X"), Integer(2)})};

    EXPECT_EQ(Variable("X").Substitute(bounds), Variable("X"));
    EXPECT_EQ(Variable("X").Infer(k, bounds, trace), Variable("X"));
}

}