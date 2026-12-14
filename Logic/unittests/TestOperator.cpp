#include "Logic/Expression.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <iostream>

namespace Angel::Logic::Test
{

TEST(Operator, Noperator)
{
    EXPECT_FALSE(Operator::none);
    EXPECT_EQ(Operator::none.MinimumOperands(), 0);
    EXPECT_EQ(Operator::none.MaximumOperands(), 0);
}

TEST(Operator, FindOperator)
{
    EXPECT_EQ(BinaryOperator::Find(L'.'), OperatorFactory::Item());
    EXPECT_EQ(Association(Id("a"), Integer(1)).GetOperator().MinimumOperands(), 2);
    EXPECT_EQ(BinaryOperator::Find(L'+'), OperatorFactory::Sum());
    EXPECT_EQ(BinaryOperator::Find(L'∧'), OperatorFactory::And());
    EXPECT_NE(OperatorFactory::Subtract(), OperatorFactory::Negative());
    EXPECT_TRUE(BinaryOperator::Find(L'⋅').IsMultiary());
    EXPECT_EQ(BinaryOperator::Find(L'∧'), BinaryOperator::Find("&"));
    EXPECT_EQ(BinaryOperator::Find("*"), BinaryOperator::Find(L'⋅'));
    EXPECT_EQ(BinaryOperator::Find(L'≠'), BinaryOperator::Find("!="));
    EXPECT_THROW(UnaryOperator::Find(""), std::invalid_argument);
    EXPECT_THROW(BinaryOperator::Find(""), std::invalid_argument);
    EXPECT_THROW(UnaryOperator::Find("*"), std::invalid_argument);
    EXPECT_THROW(BinaryOperator::Find("!"), std::invalid_argument);    
}

TEST(Operator, ConstructPrefix)
{
    EXPECT_EQ(UnaryOperator::Find(L'¬'), OperatorFactory::Negate());
    EXPECT_TRUE(UnaryOperator::Find(L'-').IsUnary());
    EXPECT_EQ(UnaryOperator::Find(L'¬'), UnaryOperator::Find("~"));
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
    EXPECT_TRUE(BinaryOperator::Find(L'>').IsComparator());
    EXPECT_EQ(BinaryOperator::Find(L'≥'), OperatorFactory::GreaterEqual());
    EXPECT_NE(BinaryOperator::Find(L'<'), BinaryOperator::Find(L'≤'));
    EXPECT_TRUE(BinaryOperator::Find(L'=').IsMultiary());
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
    EXPECT_THROW(UnaryOperator::Find(L'#'), std::invalid_argument);
    EXPECT_THROW(BinaryOperator::Find(L'#'), std::invalid_argument);
}

TEST(Operator, Precedence)
{
    EXPECT_EQ(OperatorFactory::Sum().Precedence(), OperatorFactory::Subtract().Precedence());
    EXPECT_EQ(OperatorFactory::Divide().Precedence(), OperatorFactory::Multiply().Precedence());
    EXPECT_LT(OperatorFactory::Sum().Precedence(), OperatorFactory::Multiply().Precedence());
    EXPECT_GT(OperatorFactory::Sum().Precedence(), OperatorFactory::Xor().Precedence());
    EXPECT_GT(OperatorFactory::Or().Precedence(),
        Association(Id("a"), Integer(1)).GetOperator().Precedence());
    // Postfix operators do not have Operator equivalents yet.
    // EXPECT_GT(PrefixOperator{L'$'}.Precedence(), PostfixOperator{L'²'}.Precedence());
    // EXPECT_LT(MultiOperator{L'⋅'}.Precedence(), PostfixOperator{L'²'}.Precedence());
}

TEST(Operator, AssociativeOperationsFlatten)
{
    for (const BinaryOperator* op : {&OperatorFactory::Sum(), &OperatorFactory::Multiply(),
                                     &OperatorFactory::And(), &OperatorFactory::Or(), &OperatorFactory::Xor()})
    {
        const FoldOperation inner(*op, Tuple{Id("b"), Id("c")});
        const FoldOperation outer(*op, Tuple{Id("a"), inner});
        EXPECT_EQ(outer.size(), 3) << std::string(*op);
        EXPECT_EQ(outer.back(), Id("c")) << std::string(*op);
    }
}

TEST(Operator, FactoryIteration)
{
    const auto& factory = OperatorFactory::Get();
    static_assert(std::forward_iterator<OperatorFactory::const_iterator>);
    static_assert(std::same_as<decltype(*factory.begin()), const Operator&>);

    for (const Operator* expected : {static_cast<const Operator*>(&OperatorFactory::Negative()),
                                     static_cast<const Operator*>(&OperatorFactory::Sum()),
                                     static_cast<const Operator*>(&OperatorFactory::Equal())})
    {
        auto found = std::ranges::find_if(factory, [expected](const Operator& op) { return &op == expected; });
        ASSERT_NE(found, factory.end());
        EXPECT_EQ(found.operator->(), expected);
    }

    auto it = factory.begin();
    ASSERT_NE(it, factory.end());
    auto previous = it++;
    EXPECT_NE(it, previous);
}

std::string op2str(const Operator& op, std::string lhs, std::string rhs, bool braces)
{
    std::string unbraced;
    if (op.IsUnary())
    {
        if (lhs.size() == 1)
            std::swap(lhs, rhs);
        if (op.IsPostfix())
            unbraced = lhs + std::string(op);
        else
            unbraced = std::string(op) + lhs;
    }
    else
    {
        unbraced = lhs + std::string(op) + rhs;
    }
    return braces ? std::format("({})", unbraced) : unbraced;
}

TEST(Operator, DISABLED_PrintPrecedence)
{
    const auto& operators = OperatorFactory::Get();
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

}
