#include <stdio.h>
#define LOG(format, ...) printf("[log] " format "\n", ## __VA_ARGS__)
int main(void) { LOG("starting"); LOG("%d", 3); }
