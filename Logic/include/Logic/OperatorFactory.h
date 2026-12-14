#pragma once

#include "Logic/Operator.h"
#include <iterator>
#include <map>

namespace Angel::Logic
{


class BinaryOperator;
class UnaryOperator;

class OperatorFactory 
{
    using OperatorMap = std::map<Operator::Code, const Operator*>;

public:
    class const_iterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Operator;
        using difference_type = std::ptrdiff_t;
        using pointer = const Operator*;
        using reference = const Operator&;

        const_iterator() = default;
        reference operator*() const { return *iterator->second; }
        pointer operator->() const { return iterator->second; }
        const_iterator& operator++() { ++iterator; return *this; }
        const_iterator operator++(int) { auto previous = *this; ++*this; return previous; }
        bool operator==(const const_iterator&) const = default;

    private:
        friend class OperatorFactory;
        explicit const_iterator(OperatorMap::const_iterator iterator) : iterator(iterator) {}
        OperatorMap::const_iterator iterator;
    };

    OperatorFactory();
    static const OperatorFactory& Get();
    const_iterator begin() const { return const_iterator(all.cbegin()); }
    const_iterator end() const { return const_iterator(all.cend()); }
    const Operator* Find(Operator::Code code) const;
    const UnaryOperator& FindUnary(wchar_t tag) const;
    const UnaryOperator& FindUnary(std::string_view tag) const;
    const BinaryOperator& FindBinary(wchar_t tag) const;
    const BinaryOperator& FindBinary(std::string_view tag) const;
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
    static const BinaryOperator& Associate();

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
    OperatorMap all;
};

std::string UnicodeToUtf8(wchar_t tag);

}

