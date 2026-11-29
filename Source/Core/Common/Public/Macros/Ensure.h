#pragma once

#include "Check.h"

#ifndef WITH_LOG

#define Ensure(Condition, ...) !!(Condition)

#else

#define Ensure(Condition, Severity, Message, ...)       \
    [&]()                                               \
    {						                            \
    	auto const result{ !!(Condition) };             \
        Check(result, Severity, Message, __VA_ARGS__);  \
        return result;                                  \
    }()

#endif