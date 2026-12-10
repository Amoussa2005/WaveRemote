
#ifndef PROTOCOL_DECODER_H
#define PROTOCOL_DECODER_H

#include <Arduino.h>

// Supported remote commands
enum RemoteCommand {
    CMD_UNKNOWN,
    CMD_POWER,
    CMD_VOLUME_UP,
    CMD_VOLUME_DOWN
};

// Identify a command using its protocol, address, and command code
RemoteCommand decodeCommand(
    bool isNEC,
    uint16_t address,
    uint16_t command
);

// Return the command name
const char* getCommandName(RemoteCommand command);

#endif
