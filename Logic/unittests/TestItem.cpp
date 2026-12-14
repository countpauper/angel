#include <gtest/gtest.h>
#include "Logic/Item.h"
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Summation.h"

namespace Angel::Logic::Test
{

TEST(Item, Construction)
{
	auto item = Item(List{}, Integer(3));
	EXPECT_TRUE(item);
    EXPECT_EQ(item.front(), List());
    EXPECT_EQ(item.back(), Integer(3));
    EXPECT_EQ(Expression(L'.', Tuple{List{}, Integer(3)}), item);
    EXPECT_EQ(Expression(L'.', Tuple{Set{Id("a")}, Id("a")}).Simplify(), True);
    EXPECT_THROW(Expression(L'.', Tuple{}), std::invalid_argument);
    EXPECT_THROW(Expression(L'.', (Tuple{List{}})), std::invalid_argument);
    EXPECT_EQ(Expression(L'.', (Tuple{List{}, Integer(1), Integer(2)})),
        Item({List{}, Integer(1), Integer(2)}));
    EXPECT_EQ(Item(Id("a"), Item(Id("b"), Id("c"))).back(), Item(Id("b"), Id("c")));    // Item access is a non-associative operation and therefore not flattened
}


TEST(Item, Compare)
{
	auto a = Item(List{Id("ginny")}, Id("ginny"));
	auto b = Item(List{Id("ginny")}, Id("ginny"));
	EXPECT_EQ(a, b);

	auto c = Item(List{Id("ginny")}, Id("gizmo"));
	EXPECT_NE(a, c);

	auto d = Item(List{Id("max")}, Id("ginny"));
	EXPECT_NE(a, d);
}


TEST(Item, to_string)
{
	EXPECT_EQ(to_string(Item(Variable("ginny"), Id("gizmo"))), "$ginny.gizmo");
	EXPECT_EQ(to_string(Item(List{Id("ginny")}, Id("gizmo"))), "[ginny].gizmo");
}

TEST(Item, Simplify)
{
	EXPECT_EQ(Item(Set{Id("ginny")}, Id("gizmo")).Simplify(), False);
	EXPECT_EQ(Item(List{Id("ginny")}, Id("ginny")).Simplify(), Integer(1));
	EXPECT_EQ(Item(Variable("ginny"), Id("ginny")).Simplify(), Item(Variable("ginny"), Id("ginny")));
	EXPECT_EQ(Item(Set{Association(Id("ginny"),Id("cat"))},Id("ginny")).Simplify(), Id("cat"));
    EXPECT_EQ(Item(List{Id("ginny")}, Variable("X")).Simplify(),
        Expression(List{Equation({Variable("X"), Id("ginny")})}));
    EXPECT_EQ(Item({Set{Association(Id("a"), Set{Association(Id("b"), Integer(3))})},
        Id("a"), Id("b")}).Simplify(), Integer(3));
    EXPECT_EQ(Item({Variable("C"), Id("a"), Id("b")}).Simplify(),
        Item({Variable("C"), Id("a"), Id("b")}));
    EXPECT_EQ(Item({Set{Association(Id("a"), Variable("C"))}, Id("a"), Id("b")}).Simplify(),
        Item(Variable("C"), Id("b")));
}


TEST(Item, Substitute)
{
	EXPECT_EQ(Item(Variable("C"), Id("ginny")).Substitute(Hypothesis{Equation({Variable("C"), List{Id("cat")}})}),
		Item(List{Id("cat")}, Id("ginny")));
}

TEST(Item, Matches)
{

    // $V.x, $V=[x:3] matches 3  
    EXPECT_EQ(Item(Variable("V"),Id("x")).Matches(Integer(3), 
                                {Equation({Variable("V"), Set{Association(Id("x"), Integer(3))}})}).Simplify(), 
                                True);
    // TODO [x:3].$X, matches 3 if x=$X
    // TODO $V.x, matches 3 if x:3@$V
    // TODO [x:$V].x matchex 3 if $V=3
    // TODO [$X:3].x matches 3 if $X=x
    // All this is done by matching rhs:expression with all elements in left 
}

TEST(Item, Infer)
{
	Knowledge k;
	EXPECT_EQ(k.Infer(Item(Id("five"), Summation({Integer(2), Integer(3)}))),
        Item(Id("five"), Integer(5)));
    EXPECT_EQ(k.Infer(Item({Set{Association(Id("a"), Set{Association(Id("b"), Integer(3))})},
        Id("a"), Id("b")})), Integer(3));
}


}

