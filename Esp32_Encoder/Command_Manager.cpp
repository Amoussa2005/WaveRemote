#include "Command_Manager.h"

// Values captured from the user's original TV remote (Commands.txt).
// POWER:       raw 0xF708FB04, address 0x04, command 0x08
// VOLUME UP:   raw 0xFD02FB04, address 0x04, command 0x02
// VOLUME DOWN: raw 0xFC03FB04, address 0x04, command 0x03

bool CommandManager::getCommand(ButtonID button, NECCommand &command) const {
    switch (button) {
        case BUTTON_POWER:
            command = {"POWER", 0x04, 0x08, false};
            return true;

        case BUTTON_VOLUME_UP:
            command = {"VOLUME UP", 0x04, 0x02, true};
            return true;

        case BUTTON_VOLUME_DOWN:
            command = {"VOLUME DOWN", 0x04, 0x03, true};
            return true;

        default:
            return false;
    }
}
