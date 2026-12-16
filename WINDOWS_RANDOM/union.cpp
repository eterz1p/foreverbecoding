#include "../elog.h"

struct Vec2
{
    union
    {
        int v[2];
        struct
        {
            int x;
            int y;
        };
    };
};

int main(void)
{
    Vec2 xd;
    elog("hejzehola");
    return 0;
}