#include "Logic/Operator.h"
#include "Logic/Expression.h"
#include <string>
#include <codecvt>

namespace Angel::Logic
{

std::pair<Operator::Code, const Operator*> OperatorFactory::OperatorCode(const Operator& op)
{
    return std::make_pair(op.op, &op);
}

OperatorFactory::OperatorFactory() 
    : all{
        OperatorCode(OperatorFactory::Negative()),
        OperatorCode(OperatorFactory::Negate()),
        OperatorCode(OperatorFactory::Exp()),
        OperatorCode(OperatorFactory::NaturalLog()),

        OperatorCode(OperatorFactory::Sum()),
        OperatorCode(OperatorFactory::Subtract()),
        OperatorCode(OperatorFactory::Multiply()),
        OperatorCode(OperatorFactory::Divide()),
        OperatorCode(OperatorFactory::Power()),
        OperatorCode(OperatorFactory::Logarithm()),
        OperatorCode(OperatorFactory::And()),
        OperatorCode(OperatorFactory::Or()),
        OperatorCode(OperatorFactory::Xor()),
        OperatorCode(OperatorFactory::Item()),
        OperatorCode(OperatorFactory::Associate()),
        
        OperatorCode(OperatorFactory::IfEqual()),
        OperatorCode(OperatorFactory::IfUnequal()),
        OperatorCode(OperatorFactory::IfSmaller()),
        OperatorCode(OperatorFactory::IfSmallerEqual()),
        OperatorCode(OperatorFactory::IfGreater()),
        OperatorCode(OperatorFactory::IfGreaterEqual()),
        
        OperatorCode(OperatorFactory::Equal()),
        OperatorCode(OperatorFactory::Unequal()),
        OperatorCode(OperatorFactory::Smaller()),
        OperatorCode(OperatorFactory::SmallerEqual()),
        OperatorCode(OperatorFactory::Greater()),
        OperatorCode(OperatorFactory::GreaterEqual()),
    }
{
    const_cast<UnaryOperator&>(Exp()).SetInvertible(NaturalLog());
    const_cast<UnaryOperator&>(NaturalLog()).SetInvertible(Exp());

    const_cast<BinaryOperator&>(Sum()).SetInvertible(Subtract());
    const_cast<BinaryOperator&>(Subtract()).SetInvertible(Sum(), Subtract());
    const_cast<BinaryOperator&>(Multiply()).SetInvertible(Divide());
    const_cast<BinaryOperator&>(Divide()).SetInvertible(Multiply(), Divide());
    const_cast<BinaryOperator&>(Power()).SetInvertible(Power(), Logarithm());    // TODO left (Power()) should be Power(1/X). Have some sort of lambda inverse?
    const_cast<BinaryOperator&>(Logarithm()).SetInvertible(Power());
} 

static OperatorFactory operatorFactory;
const OperatorFactory& OperatorFactory::Get()
{
    return operatorFactory;
}

const Operator* OperatorFactory::Find(Operator::Code code) const
{
    auto it = all.find(code);
    if (it== all.end())
        return nullptr;
    return it->second;
}

}