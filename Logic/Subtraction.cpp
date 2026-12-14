#include "Logic/Subtraction.h"
#include "Logic/Expression.h"
#include <cassert>
#include "Logic/Internal/FoldStrategies.h"


namespace Angel::Logic
{

class Subtract : public InvertSubsequentLeft
{

public:
    Subtract() : InvertSubsequentLeft(L'-', true)
    {
        static const Expression _identity{Integer(0)};
        identity = &_identity;
        precedence = 50; 
        description = "subtract";
    }
    Expression operator()(const Expression& lhs, const Expression& rhs) const override 
    {
        if (const auto* lhNumber = lhs.GetIf<Number>())
        {
            return *lhNumber - rhs.Cast<Number>();
        }
        else  if (const auto* lhContainer = lhs.GetIf<Container>())
        {
            return *lhContainer - rhs.Cast<Container>();
        }
        else 
        {
            assert(false); // possibly missing infer or shouldn't get here. Or perhaps during simplify? 
            return Subtraction({lhs, rhs});
        }
    }

    void AddOperand(std::string& str, unsigned index, const Expression& operand) const
    {
        auto pos = str.size();
        NewBinaryOperator::AddOperand(str, index, operand);
        if (str.size() > pos + 2 && str[pos+1]=='-') 
        {
            str.erase(str.begin() + pos);
            str[pos] = '+';
        }
    }    
};


const NewBinaryOperator& OperatorFactory::Subtract()
{
    static const Logic::Subtract subtract;
    return subtract;
}

FoldOperation Subtraction(std::initializer_list<Expression> operands)
{
    return FoldOperation(OperatorFactory::Subtract(), operands);
}

}
