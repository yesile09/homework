#include <stdlib.h>

#include "life.h"

int main(int argc, char * argv[])
{
    RunLife(atoi(argv[1]), atoi(argv[2]), atoi(argv[3]), argv[4]);
    return 0;
}