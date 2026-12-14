#pragma once

#include "Logic/Operator.h"
#include <map>

namespace Angel::Logic
{


class BinaryOperator;
class UnaryOperator;

class OperatorFactory 
{
public:
    OperatorFactory();
    static const OperatorFactory& Get();
    const Operator* Find(Operator::Code code) const;
    const UnaryOperator& FindUnary(wchar_t tag) const;
    const BinaryOperator& FindBinary(wchar_t tag) const;
    static const UnaryOperator& Negative();
    static const UnaryOperator& Negate();
    static const UnaryOperator& Exp();
    static const UnaryOperator& NaturalLog();
    
    static const BinaryOperator& Sum();
    static const BinaryOperator& Subtract();
    static const BinaryOperator& Multiply();
    static const BinaryOperator& Divide();
    static const BinaryOperator& Power();
    static const BinaryOperator& Logarithm();
    static const BinaryOperator& And();
    static const BinaryOperator& Or();
    static const BinaryOperator& Xor();
    static const BinaryOperator& Item();

    static const UnaryOperator& IfEqual();
    static const UnaryOperator& IfUnequal();
    static const UnaryOperator& IfSmaller();
    static const UnaryOperator& IfSmallerEqual();
    static const UnaryOperator& IfGreater();
    static const UnaryOperator& IfGreaterEqual();

    static const BinaryOperator& Equal();
    static const BinaryOperator& Unequal();
    static const BinaryOperator& Smaller();
    static const BinaryOperator& SmallerEqual();
    static const BinaryOperator& Greater();
    static const BinaryOperator& GreaterEqual();
private:
    std::pair<Operator::Code, const Operator*> OperatorCode(const Operator& op);
    std::map<Operator::Code, const Operator*> all;
};

std::string UnicodeToUtf8(wchar_t tag);

}

