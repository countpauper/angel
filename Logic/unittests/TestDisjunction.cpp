#include <gtest/gtest.h>
#include "Logic/Knowledge.h"
#include "Logic/Disjunction.h"
#include "Logic/Expression.h"
#include "Logic/Set.h"
#include "Logic/In.h"

namespace Angel::Logic::Test
{

TEST(Disjunction, Construction)
{
    EXPECT_TRUE(Disjunction({}).empty());
    EXPECT_TRUE(Disjunction({Expression()}).empty());
    EXPECT_EQ(Disjunction({False}).size(), 1);
    EXPECT_EQ(Expression(MultiOperator(L'∨'), {True, False}), (Disjunction({True, False})));

    EXPECT_EQ(Disjunction({False, Disjunction({True, False})}).size(), 3);
}

TEST(Disjunction, Conjunctions)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Disjunction({})), False);
    EXPECT_EQ(k.Infer(Disjunction({True})), True);
    EXPECT_EQ(k.Infer(Disjunction({True, False})), True);
    EXPECT_EQ(k.Infer(Disjunction({Disjunction({True})})), True);
    EXPECT_EQ(k.Infer(Disjunction({Disjunction({False, Integer(3), Integer(2)})})), Integer(3));
}

TEST(Disjunction, Nest)
{
    Knowledge k;
    EXPECT_EQ(k.Infer(Disjunction({Disjunction({False}), Disjunction({True})})), True);
    EXPECT_EQ(k.Infer(Disjunction({Predicate("cat")})), False);
}

TEST(Disjunction, Simplify)
{
    EXPECT_EQ((Disjunction({})).Simplify(), False);
    EXPECT_EQ((Disjunction({True})).Simplify(), True);
    EXPECT_EQ((Disjunction({Predicate("maybe"), False})).Simplify(), Predicate("maybe"));
    EXPECT_EQ((Disjunction({Predicate("maybe"), True})).Simplify(), True);
    EXPECT_EQ((Disjunction({False, False})).Simplify(), False);
    EXPECT_EQ((Disjunction({True, False})).Simplify(), True);

}

TEST(Disjunction, DISABLED_Solve) 
{
    // False ∨ X = True => X = True
    EXPECT_EQ(Disjunction({False, Variable("X")}).Solve(Variable("X"), True).Simplify(), 
        True);
    // False ∨ X = False => X = False
    EXPECT_EQ(Disjunction({False, Variable("X")}).Solve(Variable("X"), False).Simplify(), 
        False);

    // False ∨ X = False => X in (False, True)
    EXPECT_EQ(Disjunction({False, Variable("X")}).Solve(Variable("X"), False),
         In({Variable("X"), Set({False, True})}));        
}

TEST(Disjunction, Substitute)
{
	EXPECT_EQ((Disjunction({Integer(3), Variable("B")})).Substitute(Hypothesis{Equation({Variable("B"), False})}),
		(Disjunction({Integer(3), False})));
}

TEST(Disjunction, Match)
{
    EXPECT_EQ(Disjunction({Variable("B"), False}).Matches(True,
        {Equation({Variable("B"), True})}).Simplify(), True);
    EXPECT_EQ(Disjunction({Variable("B"), False}).Matches(False,
        {}).Simplify(), Equation({Variable("B"), False}));

}

TEST(Disjunction, Inference)
{
    Knowledge k;
    k.Know(Predicate("cat"));
    EXPECT_EQ(k.Infer(Disjunction({Predicate("cat")})), True);
}

TEST(Disjunction, InferShortCircuits)
{
    bool called = false;
    Function later([&called](const Knowledge&, const Hypothesis&, Trace&) -> Expression
    {
        called = true;
        return False;
    }, "later");
    Knowledge k;
    EXPECT_EQ(k.Infer(Disjunction({False, Integer(3), later})), Integer(3));
    EXPECT_FALSE(called);
}

TEST(Disjunction, InferContainer)
{
    Knowledge k;
	Set a{Id("ginny"), Id("gizmo")};
	List b{Id("max"), Id("gizmo")};
	EXPECT_EQ(k.Infer(Disjunction({a, b})), (Set{Id("max"), Id("gizmo"), Id("ginny")}));
	EXPECT_EQ(k.Infer(Disjunction({b, a})), (List{Id("max"), Id("gizmo"), Id("ginny")}));
}

TEST(Disjunction, to_string)
{
    EXPECT_EQ(to_string(Disjunction({True})), "true");
    EXPECT_EQ(to_string(Disjunction({True, False})), "true∨false");
}

}

