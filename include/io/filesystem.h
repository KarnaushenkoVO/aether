size_t filewriter(AetherContext *ctx, uint8_t *msg, size_t msg_size);
size_t filereader(AetherContext *ctx, uint8_t *buffer, size_t maxSize);
uint8_t WaitForAck(struct _AetherContext *ctx);
void Ack(struct _AetherContext *ctx, int nAck);
