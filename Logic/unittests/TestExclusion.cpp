#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Exclusion.h"
#include "Logic/Expression.h"


namespace Angel::Logic::Test
{

TEST(Exclusion, Construction)
{
    EXPECT_TRUE(Exclusion({}).empty());
    EXPECT_TRUE(Exclusion({Expression()}).empty());
    EXPECT_EQ(Exclusion({False}).size(), 1);
    EXPECT_EQ(Expression(MultiOperator(L'⊕'), {True, False}), Exclusion({True, False}));

    EXPECT_EQ(Exclusion({False, Exclusion({True, False})}).size(), 3);
}

TEST(Exclusion, Exclusions)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Exclusion({})), False);
    EXPECT_EQ(k.Infer(Exclusion({True})), True);
    EXPECT_EQ(k.Infer(Exclusion({True, False})), True);
    EXPECT_EQ(k.Infer(Exclusion({True, True})), False);
}

TEST(Exclusion, ConstructFromTuple)
{
    const Tuple operands{Variable("X"), Exclusion({True, Variable("Y")})};
    EXPECT_EQ(Exclusion(operands), Exclusion({Variable("X"), True, Variable("Y")}));
    EXPECT_EQ(operands.size(), 2);
    EXPECT_EQ(Exclusion(Tuple{}).Simplify(), False);
}

TEST(Exclusion, InferAllOperands)
{
    unsigned calls = 0;
    Function next([&calls](const Knowledge&, const Hypothesis&, Trace&) -> Expression
    {
        ++calls;
        return True;
    }, "next");
    Knowledge k;
    EXPECT_EQ(k.Infer(Exclusion({True, next, next})), True);
    EXPECT_EQ(calls, 2);
}

TEST(Exclusion, Match)
{
    EXPECT_EQ(Exclusion({Variable("B"), True}).Matches(False,
        {Equation({Variable("B"), True})}).Simplify(), True);
    EXPECT_EQ(Exclusion({Variable("B"), True}).Matches(True,
        {}).Simplify(), Equation({Variable("B"), False}));
}

TEST(Exclusion, Nest)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Exclusion({Exclusion({False}), Exclusion({True})})), True);
    EXPECT_EQ(k.Infer(Exclusion({Predicate("cat")})), False);
}


TEST(Exclusion, Simplify)
{
    EXPECT_EQ((Exclusion({})).Simplify(), False);
    EXPECT_EQ((Exclusion({Predicate("maybe"), True})).Simplify(), Negation(Predicate("maybe")));
    EXPECT_EQ((Exclusion({Predicate("maybe"), False})).Simplify(), Predicate("maybe"));
    EXPECT_EQ((Exclusion({False, Integer(3)})).Simplify(), Integer(3));
    EXPECT_EQ((Exclusion({Integer(3), False})).Simplify(), True);
    EXPECT_EQ((Exclusion({True, True})).Simplify(), False);
    EXPECT_EQ((Exclusion({True, False})).Simplify(), True);
    EXPECT_EQ((Exclusion({Id("cat"), All(List{Id("dog"), Id("bunny")})})),
        (Exclusion({Id("cat"), Id("dog"), Id("bunny")})));
}

TEST(Exclusion, DISABLED_Solve) 
{
    // True ⊕ X = True => X = False
    EXPECT_EQ(Exclusion({True, Variable("X")}).Solve(Variable("X"), True).Simplify(), 
        False);
    // X ⊕ True = False => X = True
    EXPECT_EQ(Conjunction({Variable("X"), True}).Solve(Variable("X"), True).Simplify(),
         True);
}

TEST(Exclusion, Substitute)
{
	EXPECT_EQ((Exclusion({Id("ginny"), Variable("C")})).Substitute(Hypothesis{Equation({Variable("C"), Id("gizmo")})}),
		(Exclusion({Id("ginny"), Id("gizmo")})));
}

TEST(Exclusion, Inference)
{
    Knowledge k;
    k.Know(Predicate("cat"));
    EXPECT_EQ(k.Infer(Exclusion({Predicate("cat")})), True);
}

TEST(Exclusion, InferOneTrueishValue)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Exclusion({False, Integer(3)})), Integer(3));
    EXPECT_EQ(k.Infer(Exclusion({Integer(0), True})), True);
}


TEST(Exclusion, InferContainer)
{
    Knowledge k;
	List a{Id("ginny"), Id("gizmo")};
	Set b{Id("max"), Id("gizmo")};
	EXPECT_EQ(k.Infer(Exclusion({a, b})), (List{Id("ginny"), Id("max")}));
	EXPECT_EQ(k.Infer(Exclusion({b, List{}})), b);
	EXPECT_EQ(k.Infer(Exclusion({a, a})), (List{}));
}


TEST(Exclusion, to_string)
{
    EXPECT_EQ(to_string(Exclusion({True})), "true");
    EXPECT_EQ(to_string(Exclusion({True, False})), "true⊕false");
}

}

