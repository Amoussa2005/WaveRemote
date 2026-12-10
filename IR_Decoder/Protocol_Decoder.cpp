
#include "Protocol_Decoder.h"

#define REMOTE_ADDRESS    0x04

#define POWER_CODE        0x08
#define VOLUME_UP_CODE    0x02
#define VOLUME_DOWN_CODE  0x03


RemoteCommand decodeCommand(
    bool isNEC,
    uint16_t address,
    uint16_t command
) {
    // Check communication protocol
    if (!isNEC) {
        return CMD_UNKNOWN;
    }

    // Check remote address
    if (address != REMOTE_ADDRESS) {
        return CMD_UNKNOWN;
    }

    // Identify the pressed button
    switch (command) {

        case POWER_CODE:
            return CMD_POWER;

        case VOLUME_UP_CODE:
            return CMD_VOLUME_UP;

        case VOLUME_DOWN_CODE:
            return CMD_VOLUME_DOWN;

        default:
            return CMD_UNKNOWN;
    }
}


const char* getCommandName(RemoteCommand command) {

    switch (command) {

        case CMD_POWER:
            return "POWER";

        case CMD_VOLUME_UP:
            return "VOLUME UP";

        case CMD_VOLUME_DOWN:
            return "VOLUME DOWN";

        default:
            return "UNKNOWN COMMAND";
    }
}
