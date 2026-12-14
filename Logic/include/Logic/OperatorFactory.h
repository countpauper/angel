#pragma once

#include "Logic/NewOperator.h"
#include <map>

namespace Angel::Logic
{


class NewBinaryOperator;
class NewUnaryOperator;

class OperatorFactory 
{
public:
    OperatorFactory();
    static const OperatorFactory& Get();
    const NewOperator* Find(NewOperator::Code code) const;
    const NewUnaryOperator& FindUnary(wchar_t tag) const;
    const NewBinaryOperator& FindBinary(wchar_t tag) const;
    static const NewUnaryOperator& Negative();
    static const NewUnaryOperator& Negate();
    static const NewUnaryOperator& Exp();
    static const NewUnaryOperator& NaturalLog();
    
    static const NewBinaryOperator& Sum();
    static const NewBinaryOperator& Subtract();
    static const NewBinaryOperator& Multiply();
    static const NewBinaryOperator& Divide();
    static const NewBinaryOperator& Power();
    static const NewBinaryOperator& Logarithm();
    static const NewBinaryOperator& And();
    static const NewBinaryOperator& Or();
    static const NewBinaryOperator& Xor();
    static const NewBinaryOperator& Item();

    static const NewUnaryOperator& IfEqual();
    static const NewUnaryOperator& IfUnequal();
    static const NewUnaryOperator& IfSmaller();
    static const NewUnaryOperator& IfSmallerEqual();
    static const NewUnaryOperator& IfGreater();
    static const NewUnaryOperator& IfGreaterEqual();

    static const NewBinaryOperator& Equal();
    static const NewBinaryOperator& Unequal();
    static const NewBinaryOperator& Smaller();
    static const NewBinaryOperator& SmallerEqual();
    static const NewBinaryOperator& Greater();
    static const NewBinaryOperator& GreaterEqual();
private:
    std::pair<NewOperator::Code, const NewOperator*> OperatorCode(const NewOperator& op);
    std::map<NewOperator::Code, const NewOperator*> all;
};

std::string UnicodeToUtf8(wchar_t tag);

}

