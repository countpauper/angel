#include "Logic/Knowledge.h"
#include "Logic/Conjunction.h"
#include "Logic/Disjunction.h"
#include "Logic/Expression.h"
#include "Logic/In.h"
#include <gtest/gtest.h>

namespace Angel::Logic::Test
{

TEST(Conjunction, Construction)
{
    EXPECT_TRUE(Conjunction({}).empty());
    EXPECT_TRUE(Conjunction({Expression()}).empty());
    EXPECT_EQ(Conjunction({False}).size(), 1);
    EXPECT_EQ(Expression(MultiOperator(L'∧'), {True, False}), Conjunction({True, False}));

    EXPECT_EQ(Conjunction({True, Conjunction({True, False})}).size(), 3);
}

TEST(Conjunction, ConstructFromTuple)
{
    const Tuple operands{Variable("X"), Conjunction({True, Variable("Y")})};
    EXPECT_EQ(Conjunction(operands), Conjunction({Variable("X"), True, Variable("Y")}));
    EXPECT_EQ(operands.size(), 2);
    EXPECT_EQ(Conjunction(Tuple{}).Simplify(), True);
}

TEST(Conjunction, Conjunctions)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Conjunction({})), True);
    EXPECT_EQ(k.Infer(Conjunction({True})), True);
    EXPECT_EQ(k.Infer(Conjunction({True, False})), False);
    EXPECT_EQ(k.Infer(Conjunction({Conjunction({True})})), True);
}

TEST(Conjunction, Nest)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Conjunction({Conjunction({False}), Conjunction({True})})), False);
    EXPECT_EQ(k.Infer(Conjunction({Predicate("cat")})), False);
}


TEST(Conjunction, Simplify)
{
    EXPECT_EQ((Conjunction({})).Simplify(), True);
    EXPECT_EQ((Conjunction({Predicate("maybe"), True})).Simplify(), Predicate("maybe"));
    EXPECT_EQ((Conjunction({Predicate("maybe"), False})).Simplify(), False);
    EXPECT_EQ((Conjunction({True, Integer(3)})).Simplify(), Integer(3));
    EXPECT_EQ((Conjunction({Integer(3), True})).Simplify(), True);
    EXPECT_EQ((Conjunction({True, True})).Simplify(), True);
    EXPECT_EQ((Conjunction({True, False})).Simplify(), False);
    EXPECT_EQ((Conjunction({Id("cat"), All(List{Id("dog"), Id("bunny")})})),
        (Conjunction({Id("cat"), Id("dog"), Id("bunny")})));

}

TEST(Conjunction, DISABLED_Solve) 
{
    // True ∧ X = True => X = True
    EXPECT_EQ(Conjunction({True, Variable("X")}).Solve(Variable("X"), True).Simplify(), 
        True);

    // X ∧ False = False => X = False
    EXPECT_EQ(Conjunction({Variable("X"), False}).Solve(Variable("X"), False).Simplify(),
         False);

    // True ∧ X = True => X in {True, False}
    EXPECT_EQ(Conjunction({True, Variable("X")}).Solve(Variable("X"), True), 
        In({Variable("X"), Set({False, True})}));
}

TEST(Conjunction, Substitute)
{
	EXPECT_EQ((Conjunction({Id("ginny"), Variable("C")})).Substitute(Hypothesis{Equation({Variable("C"), Id("gizmo")})}),
		(Conjunction({Id("ginny"), Id("gizmo")})));
}

TEST(Conjunction, Inference)
{
    Knowledge k;
    k.Know(Predicate("cat"));
    EXPECT_EQ(k.Infer(Conjunction({Predicate("cat")})), True);
}

TEST(Conjunction, Match)
{
    EXPECT_EQ(Conjunction({Variable("B"), True}).Matches(False,
        {Equation({Variable("B"), False})}).Simplify(), True);
    EXPECT_EQ(Conjunction({Variable("B"), True}).Matches(True, {}).Simplify(), 
        Equation({Variable("B"), True}));
}

TEST(Conjunction, InferShortCircuits)
{
    bool called = false;
    Function later([&called](const Knowledge&, const Hypothesis&, Trace&) -> Expression
    {
        called = true;
        return True;
    }, "later");
    Knowledge k;
    EXPECT_EQ(k.Infer(Conjunction({True, False, later})), False);
    EXPECT_FALSE(called);
}

TEST(Conjunction, InferLastTrueishValue)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Conjunction({True, Integer(3)})), Integer(3));
    EXPECT_EQ(k.Infer(Conjunction({Integer(3), True})), True);
    EXPECT_EQ(k.Infer(Conjunction({False, Integer(3)})), False);
}


TEST(Conjunction, InferContainer)
{
    Knowledge k;
	List a{Id("ginny"), Id("gizmo")};
	List b{Id("max"), Id("gizmo")};
	EXPECT_EQ(k.Infer(Conjunction({b, a})), (List{Id("gizmo")}));
	EXPECT_EQ(k.Infer(Conjunction({a, List{}, b})), (List{}));
}


TEST(Conjunction, to_string)
{
    EXPECT_EQ(to_string(Conjunction({True})), "true");
    EXPECT_EQ(to_string(Conjunction({True, False})), "true∧false");
    EXPECT_EQ(to_string(Conjunction({Disjunction({True, False}), False})), "(true∨false)∧false");
}

}

