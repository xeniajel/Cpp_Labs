#pragma once

#include <cstddef>
#include <iostream>

struct Command
{
    char command{};
    size_t inputRow{};
    size_t inputCol{};
};

void takeInput(Command &result);