#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

#include <Arduino.h>
#include "Button_Manager.h"

struct NECCommand {
    const char *name;
    uint8_t address;
    uint8_t command;
    bool repeatable;
};

class CommandManager {
public:
    bool getCommand(ButtonID button, NECCommand &command) const;
};

#endif
