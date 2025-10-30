#include "client.h"
#include "io/filesystem.h"

#define MAX_MESSAGE_SIZE 10000

char json_msg[] =
"{"
"\"user\": \"vladyslav\","
"\"action\": \"send_message\","
"\"timestamp\": \"2025-10-31T13:45:00Z\","
"\"payload\": {"
"    \"subject\": \"Test JSON Message\","
"    \"body\": \"This is a fake JSON message generated for testing purposes. It contains multiple fields and nested objects to exceed 200 characters and simulate a realistic message.\","
"    \"metadata\": {"
"        \"priority\": \"high\","
"        \"tags\": [\"test\", \"json\", \"example\"],"
"        \"attempts\": 1"
"    }"
"}"
"}";

int main(void) {
    AetherContext ctx = {
        .filename = "output",
        .ack_filename = "output.ack",
        .waitForAck = WaitForAck,
        .Ack = Ack,
        .writer = filewriter,
        .reader = filereader
    };
    send(&ctx, json_msg);
    return 0;
}
