#include "Engine/Interpreter.h"
#include "Parser/Grammar.h"
#include "Parser/BNF.h"
#include "Parser/SymbolStream.h"
#include "Parser/Source.h"
#include "Logic/Expression.h"
#include "Parser/Logging.h"
#include <format>
#include <unistd.h>
#include <cassert>
#include <array>

namespace Angel::Engine
{


static Logging::Tabber tab;

Parser::Syntax ConstructSyntax(std::filesystem::path fn)
{
    Parser::Grammar bnf(Parser::BNF); 
    //char buf[1024];
    // printf("cwd: %s\n", getcwd(buf, sizeof(buf))); //std::filesystem::current_path().c_str());
    Parser::FileSource angelBNF(fn);
    return bnf.Parse(angelBNF);
}

AngelInterpreter::AngelInterpreter() :
    syntax(ConstructSyntax("angel.bnf")),
    parser(syntax)
{
}

Logic::Expression GenerateExpression(const Parser::ParsedSymbol& expressionSymbol, Parser::SymbolStream& parse, bool allowId=false);
std::vector<Logic::Expression> GenerateSequence(Parser::SymbolStream& parse);


Parser::ParsedSymbol SkipTo( Parser::SymbolStream& parse, std::string_view symbol)
{
    Parser::ParsedSymbol input; 
    while(!parse.eof())
    {    
        parse >> input;
        if (input.symbol == Parser::Symbol(symbol))
        {
            return input;
        }
    }
    throw std::runtime_error(std::format("End of file when looking for {}", symbol));
}

Logic::Expression GeneratePredicateOrId( Parser::SymbolStream& parse, bool allowId)
{
    Parser::ParsedSymbol input; 
    Logic::Id id;
    Logic::List args;
    bool hasArguments = false;
    while(!parse.eof())
    {    
        parse >> input;
        if (input.symbol == Parser::Symbol("id"))
        {
            id = Logic::Id(input.location.extract());
        }
        else if (input.symbol == Parser::Symbol("sequence"))
        {
            assert(!hasArguments);  // double arguments is weird 
            hasArguments = true;
            args = Logic::List(std::move(GenerateSequence(parse)));
        }
        else if (input.symbol == Parser::Symbol("-predicate"))
        {
            break;
        }
    }
    assert(id); // error handling needed?
    if ((hasArguments) || (!allowId))
        return Logic::Predicate(id, std::move(args));
    else
        return id;
}

Logic::Expression GenerateObject(Parser::SymbolStream& parse, bool allowId)
{
    Parser::ParsedSymbol input; 
    parse >> input; 
    if (input.symbol == Parser::Symbol("predicate"))
    {
        return GeneratePredicateOrId(parse, allowId);
    }
    else if (input.symbol == Parser::Symbol("boolean"))
    {
        return Logic::Boolean(input.location.extract());
    }
    else if (input.symbol == Parser::Symbol("positive-integer"))
    {
        return Logic::Integer(input.location.extract());
    }
    else if (input.symbol == Parser::Symbol("positive-float"))
    {
        return Logic::Real(input.location.extract());
    }
    else if (input.symbol == Parser::Symbol("variable"))
    {
        return Logic::Variable(input.location.sub(1).extract());
    }
    else if (input.symbol == Parser::Symbol("string"))
    {
        return Logic::String(input.location.sub(1,-1).extract());
    }
    else if (input.symbol == Parser::Symbol("container"))
    {    
        return GenerateObject(parse, allowId);
    }
    else if (input.symbol == Parser::Symbol("list"))
    {
        Logging::Log<Logging::DEBUG>("{}[", std::string(tab));
        auto seq = GenerateSequence(parse);
        Logging::Log<Logging::DEBUG>("{}]", std::string(tab));
        return Logic::List(std::move(seq));
    }
    else if (input.symbol == Parser::Symbol("set"))
    {
        return Logic::Set(GenerateSequence(parse));
    }
    else 
    {
        throw std::runtime_error(std::format("Unexpected object type {}", std::string(input.symbol)));
    }
}

static wchar_t OperatorTag(std::string_view tag, bool unary)
{
    using Entry = std::pair<std::string_view, wchar_t>;
    static constexpr std::array unaryTags{
        Entry{"+", L'+'}, Entry{"-", L'-'}, Entry{"~", L'¬'}, Entry{"¬", L'¬'},
        Entry{"√", L'√'}, Entry{"*", L'∀'}, Entry{"∀", L'∀'},
        Entry{"@", L'∃'}, Entry{"∃", L'∃'}, Entry{"$", L'$'},
        Entry{"=", L'='}, Entry{"!=", L'≠'}, Entry{"≠", L'≠'},
        Entry{"<", L'<'}, Entry{"<=", L'≤'}, Entry{"≤", L'≤'},
        Entry{">", L'>'}, Entry{">=", L'≥'}, Entry{"≥", L'≥'}
    };
    static constexpr std::array binaryTags{
        Entry{":", L'←'}, Entry{"←", L'←'}, Entry{".", L'.'},
        Entry{"+", L'+'}, Entry{"-", L'-'}, Entry{"*", L'⋅'}, Entry{"⋅", L'⋅'},
        Entry{"/", L'÷'}, Entry{"÷", L'÷'}, Entry{"**", L'↑'}, Entry{"↑", L'↑'},
        Entry{"//", L'↓'}, Entry{"↓", L'↓'}, Entry{"&", L'∧'}, Entry{"∧", L'∧'},
        Entry{"|", L'∨'}, Entry{"∨", L'∨'}, Entry{"^", L'⊕'}, Entry{"⊕", L'⊕'},
        Entry{"=", L'='}, Entry{"!=", L'≠'}, Entry{"≠", L'≠'},
        Entry{"<", L'<'}, Entry{"<=", L'≤'}, Entry{"≤", L'≤'},
        Entry{">", L'>'}, Entry{">=", L'≥'}, Entry{"≥", L'≥'},
        Entry{"@", L'∈'}, Entry{"∈", L'∈'}, Entry{"!@", L'∉'}, Entry{"∉", L'∉'},
        Entry{"@@", L'⊆'}, Entry{"⊆", L'⊆'}, Entry{"!@@", L'⊈'}, Entry{"⊈", L'⊈'},
        Entry{"⊇", L'⊇'}, Entry{"⊉", L'⊉'}
    };
    if (unary)
    {
        for (const auto& entry : unaryTags)
            if (entry.first == tag)
                return entry.second;
    }
    else
    {
        for (const auto& entry : binaryTags)
            if (entry.first == tag)
                return entry.second;
    }
    throw std::invalid_argument(std::format("Unknown operator {}", tag));
}

using UnaryOperators = std::stack<wchar_t>;

Logic::Expression GenerateUnaryOperation(UnaryOperators& operators, Logic::Expression&& operand)
{
    while (!operators.empty())
    {
        auto op = operators.top();
        operators.pop();
        operand = Logic::Expression(op, std::move(operand));
    }
    return operand;
}

Logic::Expression GenerateValue(Parser::SymbolStream& parse, bool allowId)
{
    Parser::ParsedSymbol input;
    UnaryOperators unary_ops;
    while(!parse.eof())
    {      
        parse >> input;
        if (input.symbol == Parser::Symbol("prefix-operator"))
        {
            unary_ops.push(OperatorTag(input.location.extract(), true));
        }        
        if (input.symbol == Parser::Symbol("braced-expression"))
        {
            Logic::Expression expression = GenerateExpression(SkipTo(parse, "expression"), parse, allowId);
            return GenerateUnaryOperation(unary_ops, std::move(expression));
        }
        else if (input.symbol == Parser::Symbol("object"))
        {   
            Logic::Expression expression = GenerateObject(parse, allowId);
            return GenerateUnaryOperation(unary_ops, std::move(expression));
        }
    }
    throw std::runtime_error("Unexpected end of file when looking for value");
}

struct BinaryOperand
{
    wchar_t tag;
    const Logic::BinaryOperator& op;
    Logic::Expression value;
};

static Logic::Expression GenerateBinaryOperation(Logic::Expression lhs, std::vector<BinaryOperand>& operands,
    std::size_t& next, unsigned minimumPrecedence)
{
    while (next < operands.size() && operands[next].op.Precedence() >= minimumPrecedence)
    {
        const auto tag = operands[next].tag;
        const auto& op = operands[next].op;
        Logic::Tuple terms;
        terms.push_back(std::move(lhs));
        do
        {
            auto rhs = std::move(operands[next++].value);
            terms.push_back(GenerateBinaryOperation(std::move(rhs), operands, next, op.Precedence() + 1));
        } while (op.IsMultiary() && next < operands.size() && operands[next].tag == tag);
        lhs = Logic::Expression(tag, std::move(terms));
    }
    return lhs;
}


Logic::Expression GenerateExpression(const Parser::ParsedSymbol& expressionSymbol, Parser::SymbolStream& parse, bool allowId)
{
    Parser::ParsedSymbol input;
    Logic::Expression expression;
    std::vector<BinaryOperand> operands;
    ++tab;
    while(!parse.eof())
    {   
        parse >> input;
        if (input.symbol == Parser::Symbol("binary-operator"))
        {
            auto operatorTag = input.location.extract();
            wchar_t op = OperatorTag(operatorTag, false);
            if (!expression)
                throw std::runtime_error(std::format("Unexpected operator {} must follow operand", operatorTag));

            const auto& binary = Logic::BinaryOperator::Find(op);
            operands.push_back({op, binary, GenerateValue(parse, allowId)});
        }
        if (input.symbol == Parser::Symbol("prefix-operator"))
        {
            assert(false);  // these should be in GenerateValue now 
        }
        if (input.symbol == Parser::Symbol("value"))
        {
            expression = GenerateValue(parse, allowId);
        }
        else if (input.symbol == Parser::Symbol("-expression"))
        {
            assert(expression);
            std::size_t next = 0;
            expression = GenerateBinaryOperation(std::move(expression), operands, next, 0);
            Logging::Log<Logging::DEBUG>("{}`{}` = {}", std::string(tab), expressionSymbol.location.extract(), Logic::to_string(expression));
            break;
        }
        assert(input.symbol != Parser::Symbol("sequence"));
        assert(input.symbol != Parser::Symbol("-sequence"));
    }
    
    --tab;
    return expression;
}

std::vector<Logic::Expression> GenerateSequence(Parser::SymbolStream& parse)
{
    std::vector<Logic::Expression> result;
    Parser::ParsedSymbol input;
    while(!parse.eof())
    {      
        parse >> input;
        if (input.symbol == Parser::Symbol("expression"))
        {
            result.emplace_back(GenerateExpression(input, parse, true));
        }
        else if (input.symbol == Parser::Symbol("-sequence"))
        {
            break;
        }
    }
    return result;
}


void GenerateAxiom(Parser::SymbolStream& parse, Logic::Knowledge& knowledge)
{
    Parser::ParsedSymbol input; 
    Logic::Predicate predicate;
    while(!parse.eof())
    {
        parse >> input;
        if (input.symbol == Parser::Symbol("predicate"))
        {
            assert(!predicate && "Generate predicated was not moved to knowledge");
            auto expression = GeneratePredicateOrId(parse, false);
            predicate = expression.Get<Logic::Predicate>();
        }    
        else if (input.symbol == Parser::Symbol("axioms") || 
                 input.symbol == Parser::Symbol("-axioms"))
        {
            if (predicate)
            {
                assert(!tab);
                Logging::Log<Logging::INFO>("> {}", Logic::to_string(predicate));
                knowledge.Know(std::move(predicate));
            }
            return;
        }
        else if (input.symbol == Parser::Symbol("expression"))
        {
            Logic::Expression terms = GenerateExpression(input, parse, true);
            Logic::Association clause{std::move(predicate), std::move(terms)};
            assert(!tab);
            Logging::Log<Logging::INFO>("# {}", Logic::to_string(clause));
            knowledge.Know(std::move(clause));
            return;
        }
    }
}

std::size_t GenerateKnowledge(const Parser::Source& source, Parser::SymbolStream& parse, Logic::Knowledge& knowledge)
{
    Parser::ParsedSymbol input; 
    std::size_t count = 0;
    while(!parse.eof())
    {
        parse >> input;
        if (input.symbol == Parser::Symbol("knowledge"))
        {
            auto trailing = source.span(input.location.size());

            if (!trailing.empty())
            {
                throw std::runtime_error(std::format("Trailing input at {}: {}",
                    std::string(trailing), 
                    trailing.extract()));
            }
        }
        if (input.symbol == Parser::Symbol("axiom"))
        {
            GenerateAxiom(parse, knowledge);
            ++count;
        }
    }
    return count;
}

template<std::ostream* log>
void LogParse(Parser::SymbolStream copy)
{
    Logging::Tabber parsetab;
    Parser::ParsedSymbol input; 
    std::stack<Parser::SourceSpan> spans;
    while(!copy.eof())
    {
        copy >> input;
        if (spans.empty())
        {
            parsetab = 0;
        }
        while(!spans.empty() && !input.location.in(spans.top())) 
        {
            spans.pop();
            --parsetab;
        }
        spans.push(input.location);
        ++parsetab;
        if (input.location.empty())
        {
            Logging::Log<log>("{}{}",std::string(parsetab), std::string(input.symbol));
        }
        else 
        {
            Logging::Log<log>("{}{} {} [{}..{}]", 
                std::string(parsetab), std::string(input.symbol), 
                input.location.extract(), input.location.from, input.location.from + input.location.length-1);
        }
    }   
}

std::size_t AngelInterpreter::Interpret(const Parser::Source& source, Logic::Knowledge& knowledge )
{
    Parser::SymbolStream os;
    parser.Parse(source, os);
    tab = 0;
    LogParse<Logging::OFF>(os);
    return GenerateKnowledge(source, os, knowledge);
}    

Logic::Expression AngelInterpreter::InterpretQuery(const ::Parser::Source& source)
{
    Parser::SymbolStream os;
    parser.Parse(source, os, "query"); 
    tab = 0;
    return GenerateExpression(SkipTo(os, "expression"), os);
}

}