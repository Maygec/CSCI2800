#include <stdio.h>
#include <stdlib.h>
int main()  {

    /* The 0x prefix indicates a hexadecimal number... */
    //int z = 0x534f4143;
    int z = 0x4F52455A;
    char * c = (char *)&z;

    printf( "%c", *c++ );
    printf( "%c", *c++ );
    printf( "%c", *c++ );
    printf( "%c\n", *c++ );

    return EXIT_SUCCESS;

}

/*
CAOS → little-endian
SOAC → big-endian
*/
