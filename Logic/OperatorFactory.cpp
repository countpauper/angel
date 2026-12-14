#include "Logic/NewOperator.h"
#include "Logic/Expression.h"
#include <string>
#include <codecvt>

namespace Angel::Logic
{

std::pair<NewOperator::Code, const NewOperator*> OperatorFactory::OperatorCode(const NewOperator& op)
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
    const_cast<NewUnaryOperator&>(Exp()).SetInvertible(NaturalLog());
    const_cast<NewUnaryOperator&>(NaturalLog()).SetInvertible(Exp());

    const_cast<NewBinaryOperator&>(Sum()).SetInvertible(Subtract());
    const_cast<NewBinaryOperator&>(Subtract()).SetInvertible(Sum(), Subtract());
    const_cast<NewBinaryOperator&>(Multiply()).SetInvertible(Divide());
    const_cast<NewBinaryOperator&>(Divide()).SetInvertible(Multiply(), Divide());
    const_cast<NewBinaryOperator&>(Power()).SetInvertible(Power(), Logarithm());    // TODO left (Power()) should be Power(1/X). Have some sort of lambda inverse? 
    const_cast<NewBinaryOperator&>(Logarithm()).SetInvertible(Power());
} 

static OperatorFactory operatorFactory;
const OperatorFactory& OperatorFactory::Get()
{
    return operatorFactory;
}

const NewOperator* OperatorFactory::Find(NewOperator::Code code) const
{
    auto it = all.find(code);
    if (it== all.end())
        return nullptr;
    return it->second;
}

}