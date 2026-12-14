#include "Logic/Expression.h"
#include <gtest/gtest.h>

namespace Angel::Logic::Test
{

TEST(Operator, Noperator)
{
    EXPECT_FALSE(NewOperator::none);
    EXPECT_EQ(NewOperator::none.MinimumOperands(), 0);
    EXPECT_EQ(NewOperator::none.MaximumOperands(), 0);
}

TEST(Operator, FindOperator)
{
    EXPECT_EQ(NewBinaryOperator::Find(L'.'), OperatorFactory::Item());
    EXPECT_EQ(Association(Id("a"), Integer(1)).GetOperator().MinimumOperands(), 2);
    EXPECT_EQ(NewBinaryOperator::Find(L'+'), OperatorFactory::Sum());
    EXPECT_EQ(NewBinaryOperator::Find(L'∧'), OperatorFactory::And());
    EXPECT_NE(OperatorFactory::Subtract(), OperatorFactory::Negative());
    EXPECT_TRUE(NewBinaryOperator::Find(L'⋅').IsMultiary());

    //EXPECT_EQ(NewBinaryOperator::Find(L'∧'), NewBinaryOperator::Find("&"));
    //EXPECT_EQ(NewBinaryOperator::Find("*"), NewBinaryOperator::Find(L'⋅'));
}

TEST(Operator, ConstructPrefix)
{
    EXPECT_EQ(NewUnaryOperator::Find(L'¬'), OperatorFactory::Negate());
    EXPECT_TRUE(NewUnaryOperator::Find(L'-').IsUnary());
    //EXPECT_EQ(NewUnaryOperator::Find(L'¬'), NewUnaryOperator::Find("~"));
    // Unary positive and square root have no corresponding operators yet.
    // EXPECT_TRUE(PrefixOperator(L'+'));
    // EXPECT_NE(PrefixOperator(L'√'), PrefixOperator("~"));
}

// TEST(Operator, ConstrucPostfix)
// {
//     EXPECT_TRUE(PostfixOperator(L'+'));
//     EXPECT_NE(PostfixOperator(L'²'), PostfixOperator("³"));
//     EXPECT_EQ(PostfixOperator(L'-').Operands(), 1);
//     static_assert(sizeof(PostfixOperator)==4);
// }

TEST(Operator, ConstructOrder)
{
    EXPECT_TRUE(NewBinaryOperator::Find(L'>').IsComparator());
    EXPECT_EQ(NewBinaryOperator::Find(L'≥'), OperatorFactory::GreaterEqual());
    EXPECT_NE(NewBinaryOperator::Find(L'<'), NewBinaryOperator::Find(L'≤'));
    EXPECT_TRUE(NewBinaryOperator::Find(L'=').IsMultiary());
}

TEST(Operator, String)
{
    EXPECT_EQ(std::string(OperatorFactory::And()), "∧");
    EXPECT_EQ(std::string(OperatorFactory::Unequal()), "≠");
}

TEST(Operator, Description)
{
    EXPECT_EQ(OperatorFactory::Or().Description(), "or");
    // EXPECT_EQ(OldFilter("@").Description(), "any of");
}

TEST(Operator, Operate)
{
    EXPECT_EQ(OperatorFactory::Divide()(Real(1), Integer(2)), Real(0.5));
}

TEST(Operator, RemarkIsNotAnOperator)
{
    EXPECT_THROW(NewUnaryOperator::Find(L'#'), std::invalid_argument);
    EXPECT_THROW(NewBinaryOperator::Find(L'#'), std::invalid_argument);
}

TEST(Operator, Precedence)
{
    EXPECT_EQ(OperatorFactory::Sum().Precedence(), OperatorFactory::Subtract().Precedence());
    EXPECT_EQ(OperatorFactory::Divide().Precedence(), OperatorFactory::Multiply().Precedence());
    EXPECT_LT(OperatorFactory::Sum().Precedence(), OperatorFactory::Multiply().Precedence());
    EXPECT_GT(OperatorFactory::Sum().Precedence(), OperatorFactory::Xor().Precedence());
    EXPECT_GT(OperatorFactory::Or().Precedence(),
        Association(Id("a"), Integer(1)).GetOperator().Precedence());
    // Postfix operators do not have NewOperator equivalents yet.
    // EXPECT_GT(PrefixOperator{L'$'}.Precedence(), PostfixOperator{L'²'}.Precedence());
    // EXPECT_LT(MultiOperator{L'⋅'}.Precedence(), PostfixOperator{L'²'}.Precedence());
}

/*
std::string op2str(Operator op, std::string lhs, std::string rhs, bool braces)
{
    std::string unbraced;
    if (op.Operands()==1)
    {
        if (lhs.size() == 1)
            std::swap(lhs, rhs);
        if (op.IsPrefix())
            unbraced = std::string(op) + lhs;
        else
            unbraced = lhs + std::string(op);
    }
    else
        unbraced = lhs + std::string(op) + rhs;
    return braces ? std::format("({})", unbraced) : unbraced;
}

TEST(Operator, DISABLED_PrintPrecedence)
{
    auto operators = Operator::All();
    for (const auto& first_op : operators)
    {
        for (const auto& second_op : operators)
        {
            if (first_op.Precedence() == second_op.Precedence())
                std::cout << "= " << op2str(second_op, op2str(first_op, "X", "Y", false), "Z", false) << std::endl;
            else if (first_op.Precedence() > second_op.Precedence())
                std::cout << "> " << op2str(second_op, op2str(first_op, "X", "Y", true), "Z", false) << std::endl;
            else
                std::cout << "< " << op2str(first_op, "X", op2str(second_op, "Y", "Z", true), false) << std::endl;
        }
    }
}
*/

}
