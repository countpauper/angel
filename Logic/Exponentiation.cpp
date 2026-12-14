#include "Logic/Exponentiation.h"
#include "Logic/Expression.h"
#include "Logic/Internal/FoldStrategies.h"
#include <cmath>
#include <cassert>

namespace Angel::Logic
{

bool NeedsBracesAround(std::string_view expression)
{
    if (expression.empty())
        return false;
    if (expression.front() == '-')
        return true;
    if (expression.starts_with("√"))
        return true;
    if (expression.ends_with("²"))
        return true;
    if (expression.ends_with("³"))
        return true;
    return false;
}


bool AddSpecialExponent(std::string& str, unsigned index, const Expression& exponent)
{   
    if (index && (exponent==Real(2.0) || exponent==Integer(2)))
    {
        if (NeedsBracesAround(str))
            str = std::format("({})²", str);
        else 
            str += "²";
        return true;
    }
    else if (index  && (exponent==Real(3.0) || exponent==Integer(3)))
    {
        if (NeedsBracesAround(str))
            str = std::format("({})³", str);
        else
            str += "³";
        return true;
    }
    else if (index && exponent==Real(0.5))
    {
        if (index > 1 || NeedsBracesAround(str))
            str = "√(" + str + ")";
        else
            str = "√" + str;;
        return true;
    }
    return false;
}

class Exp : public UnaryOperator
{
public:
    Exp() : UnaryOperator(L'↑')
    {
        precedence = 71; 
        description = "exponent";
    }

    Expression operator()(const Expression& operand) const override 
    {
        if (auto maybeNumber = operand.GetIf<Number>()) 
        {
            if (auto maybeReal = maybeNumber->GetIf<Real>())
            {
                return Real(std::exp(double(*maybeReal)));
            }
            else if (auto maybeInt = maybeNumber->GetIf<Integer>())
            {   // power of 2 ?
                return Integer(1 << long(*maybeInt));
            }
            else if (auto maybeBool = maybeNumber->GetIf<Boolean>())
            {
                if (bool(*maybeBool))
                    return Real(1.0);
                else 
                    return Real(std::exp(1.0));
            }
            else 
            {
                assert(false);  // complex (or whatever) not yet implemented
            }
        }
        else 
        {
            return Exponentiation({operand});
        }
    } 

    void AddOperand(std::string& str, unsigned index, const Expression& operand) const
    {
        str += "e";
        if (!AddSpecialExponent(str, index+1, operand))
        {
            str += std::string(*this);
            if (NeedsBracesAround(operand, index))
                str += std::format("({})", to_string(operand));
            else 
                str += to_string(operand);
        }
    }
};

const UnaryOperator& OperatorFactory::Exp()
{
    static const Logic::Exp op;
    return op;
}

class Power : public NonCommutativeRight
{
public:
    Power() : NonCommutativeRight(L'↑', true)
    {
        static const Expression _identity{Integer(1)};
        identity = &_identity;
        unary = &OperatorFactory::Exp();
        precedence = 70; 
        altTag = "**";
        description = "power";
    }
    Expression operator()(const Expression& lhs, const Expression& rhs) const override 
    {
        if (const auto* lhNumber = lhs.GetIf<Number>())
        {
            return *lhNumber ^ rhs.Cast<Number>();
        }
        else 
        {
            assert(false); // possibly missing infer or shouldn't get here. Or perhaps during simplify? 
            return Exponentiation({lhs, rhs});
        }
    }
    void AddOperand(std::string& str, unsigned index, const Expression& operand) const
    {
        if (!AddSpecialExponent(str, index, operand)) 
        {
            BinaryOperator::AddOperand(str, index, operand);
        }
    }    
};

const BinaryOperator& OperatorFactory::Power()
{
    static const Logic::Power power;
    return power;
}

FoldOperation Exponentiation(std::initializer_list<Expression> operands)
{
    return FoldOperation( OperatorFactory::Power(), operands);
}

}
