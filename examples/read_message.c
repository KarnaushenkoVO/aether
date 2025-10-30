#include "client.h"
#include "io/filesystem.h"
#include <stdio.h>

#define MAX_MESSAGE_SIZE 10000

int main(void) {
    AetherContext ctx = {
        .filename = "output",
        .ack_filename = "output.ack",
        .waitForAck = WaitForAck,
        .Ack = Ack,
        .writer = filewriter,
        .reader = filereader
    };
    
    char buffer[MAX_MESSAGE_SIZE];
    get(&ctx, buffer, (size_t)MAX_MESSAGE_SIZE);
    printf("MESSAGE: %s\n", buffer);
    return 0;
}
