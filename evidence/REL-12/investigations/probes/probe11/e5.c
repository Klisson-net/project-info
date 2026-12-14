#define BUFFER_SIZE 256
#if BUFFER_SIZE < 1024
#warning "BUFFER_SIZE is small: reading large files will be slow"
#endif
int main(void) { return 0; }
