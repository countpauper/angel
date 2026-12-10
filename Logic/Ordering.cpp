#include "Logic/Internal/Ordering.h"
#include "Logic/Expression.h"
#include <sstream>
#include <string>

namespace Angel::Logic
{

OldOrdering& OldOrdering::operator=(const OldOrdering& e)
{
    OrderingVariant::operator=(e);
    return *this;
}

std::size_t OldOrdering::size() const
{
    return std::visit(
        [this](const auto& obj)
        {
            return obj.size();
        }, *this);   
}

Expression OldOrdering::Simplify() const
{
    return std::visit(
        [this](const auto& obj) -> Expression
        {
            return obj.Simplify();
        }, *this);      
}

Set OldOrdering::Assumptions() const
{
    return std::visit(
        [this](const auto& obj)
        {
            return obj.Assumptions();
        }, *this);
}

bool OldOrdering::HasLeftAssumption() const
{
    return std::visit(    
        [this](const auto& obj)
        {
            return obj.HasLeftAssumption();
        }, *this);   
}


OldOrdering OldOrdering::Substitute(const Hypothesis& hypothesis) const
{
    return std::visit(
        [&hypothesis](const auto& obj) -> OldOrdering
        {
            return OldOrdering(obj.Substitute(hypothesis));
        },   *this);      
}


Expression OldOrdering::Matches(const Expression& e, const Hypothesis& hypothesis) const 
{
    return std::visit(
        [&e, &hypothesis](const auto& obj) 
        {
            return obj.Matches(e, hypothesis);
        },   *this);    
}

Expression OldOrdering::Infer(const class Knowledge& knowledge, const Hypothesis& hypothesis, Trace& trace) const
{
    return std::visit(
        [&knowledge, &hypothesis, &trace](const auto& obj) -> Expression {
            return obj.Infer(knowledge, hypothesis, trace);
        }, *this);
}

OldOrdering::operator bool() const
{
    return size()!=0;
}

Order OldOrdering::GetOrder() const
{
    return std::visit(
        [](const auto& obj) 
        {
            return obj.ope;
        },   *this);    
}

std::string OldOrdering::Summary() const
{
    return std::format("{} with {} operands", GetOrder().Description(), size());
}    

bool OldOrdering::operator==(const OldOrdering& rhs) const
{
    return std::visit(
        [this](const auto& rho)
        {
            return operator==(rho);
        }, rhs);
}


bool OldOrdering::operator<(const OldOrdering& o) const
{
    return Hash() < o.Hash();
}

std::string to_string(const OldOrdering& c)
{
    std::stringstream ss;
    ss << c;
    return ss.str();
}

std::ostream& operator<<(std::ostream& s, const OldOrdering& c)
{

    std::visit(
        [&s](const auto& obj)
        {
            // TODO: operand to string with GetOperator()
            s << obj;
        }, c);
    return s;
}

}