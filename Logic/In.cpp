#include "Logic/In.h"
#include <stdexcept>

namespace Angel::Logic
{

FoldOperation In(std::initializer_list<Expression>)
{
    throw std::runtime_error("In is not implemented");
}

}
