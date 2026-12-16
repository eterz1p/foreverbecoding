#include <stdio.h>
#include <stdint.h>

void print_version(uint32_t version)
{
    uint32_t version_major = version >> 24;
    uint32_t version_minor = (version >> 16 & 0xff);
    uint32_t version_patch = (version & 0xffff);
    printf("major: %u minor: %u patch: %u", version_major, version_minor, version_patch);
}

int main(void)
{
    uint32_t version_major = 3u;    
    uint32_t version_minor = 5u;    
    uint32_t version_patch = 128u;
    uint32_t mask_me = 0;
    mask_me = (version_major << 24 | version_minor << 16 | version_patch);
    // 00000000 00000000 00000000 00000000
    // 00000011 00000000 00000000 00000000
    // 00000011 00000101 00000000 10000000
    printf("[%u]\n", mask_me);
    print_version(mask_me);
    return 0;
}
