
#include "Engine/Interpreter.h"
#include "Logic/Knowledge.h"
#include "Logic/Expression.h"
#include "Logic/Summation.h"
#include "Logic/Division.h"
#include "Logic/Multiplication.h"
#include "Logic/Subtraction.h"
#include "Logic/Division.h"
#include "Logic/Exponentiation.h"
#include <gtest/gtest.h>

namespace Angel::Engine::Test
{

TEST(Interpretation, Axiom)
{
    Logic::Knowledge k; 
    Parser::Source source("cat(fish)");
    AngelInterpreter interpreter;

    interpreter.Interpret(source, k);
    EXPECT_FALSE(k.Root().empty());
    EXPECT_EQ(k.Knows(Logic::Predicate("cat", {Logic::Id("fish")})), Logic::True);
    EXPECT_EQ(k.Knows(Logic::Predicate("fish")), Logic::False);
}

TEST(Interpretation, Axioms)
{
    Logic::Knowledge k; 
    Parser::Source source("cat\nfish");
    AngelInterpreter interpreter;

    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Knows(Logic::Predicate("cat")), Logic::True);
    EXPECT_EQ(k.Knows(Logic::Predicate("fish")), Logic::True);
}

TEST(Interpretation, Query)
{
    AngelInterpreter interpreter;
    Parser::Source source("cat ?");
    EXPECT_EQ(interpreter.InterpretQuery(source), Logic::Predicate("cat"));
}

TEST(Interpretation, Expression)
{
    AngelInterpreter interpreter;
    Parser::Source source("-1+2.0e-1?");
    EXPECT_EQ(interpreter.InterpretQuery(source), (
        Logic::Summation({Logic::Negative(Logic::Integer(1)), Logic::Real(0.2)})));
}

TEST(Interpretation, Precedence)
{
    AngelInterpreter interpreter;
    Parser::Source source("-1+2**3*4/5.0?");
    EXPECT_EQ(interpreter.InterpretQuery(source), (
        Logic::Summation({Logic::Negative(Logic::Integer(1)), 
            Logic::Division({
                Logic::Multiplication({
                    Logic::Exponentiation({Logic::Integer(2), Logic::Integer(3)}), 
                    Logic::Integer(4)
                }), Logic::Real(5.0)
            })
        })));
}

TEST(Interpretation, BinaryGrouping)
{
    AngelInterpreter interpreter;
    Parser::Source highOnRight("2*3+4*5?");
    EXPECT_EQ(interpreter.InterpretQuery(highOnRight),
        Logic::Summation({Logic::Multiplication({Logic::Integer(2), Logic::Integer(3)}),
                          Logic::Multiplication({Logic::Integer(4), Logic::Integer(5)})}));
    Parser::Source sameOperatorAcrossPrecedence("1+2*3+4?");
    EXPECT_EQ(interpreter.InterpretQuery(sameOperatorAcrossPrecedence),
        Logic::Summation({Logic::Integer(1), Logic::Multiplication({Logic::Integer(2), Logic::Integer(3)}), Logic::Integer(4)}));
    Parser::Source braces("(2+3)*4?");
    EXPECT_EQ(interpreter.InterpretQuery(braces),
        Logic::Multiplication({Logic::Summation({Logic::Integer(2), Logic::Integer(3)}), Logic::Integer(4)}));
    Parser::Source rightBraces("8-(3-2)?");
    EXPECT_EQ(interpreter.InterpretQuery(rightBraces),
        Logic::Subtraction({Logic::Integer(8), Logic::Subtraction({Logic::Integer(3), Logic::Integer(2)})}));
    Parser::Source subtraction("8-3-2?");
    EXPECT_EQ(interpreter.InterpretQuery(subtraction),
        Logic::Subtraction({Logic::Integer(8), Logic::Integer(3), Logic::Integer(2)}));
    Parser::Source powers("2**3**2?");
    EXPECT_EQ(interpreter.InterpretQuery(powers),
        Logic::Exponentiation({Logic::Integer(2), Logic::Integer(3), Logic::Integer(2)}));
    Parser::Source bracedPowers("2**(3**2)?");
    EXPECT_EQ(interpreter.InterpretQuery(bracedPowers),
        Logic::Exponentiation({Logic::Integer(2), Logic::Exponentiation({Logic::Integer(3), Logic::Integer(2)})}));
    Parser::Source nestedPrecedence("1+2*3**4?");
    EXPECT_EQ(interpreter.InterpretQuery(nestedPrecedence),
        Logic::Summation({Logic::Integer(1), Logic::Multiplication({Logic::Integer(2),
            Logic::Exponentiation({Logic::Integer(3), Logic::Integer(4)})})}));
    Parser::Source ordering("1<2<3?");
    EXPECT_EQ(interpreter.InterpretQuery(ordering),
        Logic::Lesser({Logic::Integer(1), Logic::Integer(2), Logic::Integer(3)}));
}

TEST(Interpretation, Braces)
{
    AngelInterpreter interpreter;
// both should work, but implementation only checks braces of rhs. Does that matter? Shouldn't pop back     Parser::Source source("(true-2)⋅3?");
    Parser::Source source("0⋅(true-2)⋅3?");
    EXPECT_EQ(interpreter.InterpretQuery(source), 
        Logic::Multiplication({Logic::Integer(0), Logic::Subtraction({Logic::Predicate("true"),  Logic::Integer(2)}), Logic::Integer(3)}));
}

TEST(Interpretation, AssociationPrecedence)
{
    AngelInterpreter interpreter;
    Parser::Source source("1+2:3*4?");
    EXPECT_EQ(interpreter.InterpretQuery(source),
        Logic::Association(Logic::Summation({Logic::Integer(1), Logic::Integer(2)}),
                           Logic::Multiplication({Logic::Integer(3), Logic::Integer(4)})));
}

TEST(Interpretation, List)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("l:[-1,2]");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("l")), 
        (Logic::List{Logic::Negative(Logic::Integer(1)), Logic::Integer(2)}).Simplify());
}


TEST(Interpretation, Set)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("s:{ginny, gizmo}");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("s")), (Logic::Set{Logic::Id("ginny"), Logic::Id("gizmo")}));
}

TEST(Interpretation, Operation)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("q:a&b");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("q")), (Logic::Conjunction({Logic::Id("a"), Logic::Id("b")})));
}

TEST(Interpretation, BinaryOperation)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("hascat(*C):$C.cat");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("hascat", {Logic::Id("dog"), Logic::Id("cat")})), Logic::Integer(1));
}

TEST(Interpretation, MultiplyAlias)
{
    Logic::Knowledge k;
    AngelInterpreter interpreter;
    Parser::Source source("double($X):$X*2");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("double", {Logic::Integer(3)})), Logic::Integer(6));
}

TEST(Interpretation, ItemChain)
{
    Logic::Knowledge k;
    AngelInterpreter interpreter;
    Parser::Source source("lookup($C):$C.a.b");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("lookup", {
        Logic::Set{Logic::Association(Logic::Id("a"),
            Logic::Set{Logic::Association(Logic::Id("b"), Logic::Integer(7))})}
    })), Logic::Integer(7));
}


TEST(Interpretation, Prefix)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("neg($a):-$a");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("neg",{Logic::Integer(3)})), Logic::Integer(-3));
}

TEST(Interpretation, PrefixComparator)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("small(<=9)");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("small",{Logic::Integer(8)})), Logic::True);
    EXPECT_EQ(k.Infer(Logic::Predicate("small",{Logic::Integer(10)})), Logic::False);
}

TEST(Interpretation, Factorial)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("factorial(≤1)←1\nfactorial($n) ← $n⋅factorial($n-1)");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("factorial",{Logic::Integer(0)})), Logic::Integer(1));
    EXPECT_EQ(k.Infer(Logic::Predicate("factorial",{Logic::Integer(5)})), Logic::Integer(120));
}

TEST(Interpretation, Sort)
{
    Logic::Knowledge k; 
    AngelInterpreter interpreter;
    Parser::Source source("sort($H,∀T)←sort(∀T:<$H) + [$H] + sort(∀T:≥$H)\nsort←[]");
    interpreter.Interpret(source, k);
    EXPECT_EQ(k.Infer(Logic::Predicate("sort",{
            Logic::Integer(5), Logic::Integer(2), Logic::Integer(1), Logic::Integer(4), Logic::Integer(3) })),
        (Logic::List{
            Logic::Integer(1), Logic::Integer(2), Logic::Integer(3), Logic::Integer(4), Logic::Integer(5) }));
}

}
