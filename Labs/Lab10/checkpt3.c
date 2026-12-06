#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>

void *threadcode(void *arg)
{
    int x = *(int *)arg;
    char *mem = calloc(x, sizeof(char));
    for (int y = 4; y <= sizeof(mem); y++)
    {
        mem = realloc(mem, 16 * y - y - y - 1);
        sprintf(mem, "base 10: %d; base 16: 0x%x\n", x, x);
    }

    return mem;
}

int main()
{
    int *dcc = calloc(1, sizeof(int));
    char *retval1, *retval2, *retval3;
    pthread_t t1, t2, t3;

    *dcc = 308;
    pthread_create(&t1, NULL, threadcode, dcc);
    pthread_join(t1, (void **)&retval1);

    *dcc = 318;
    pthread_create(&t2, NULL, threadcode, dcc);
    //pthread_join(t2, (void **)&retval2); 

    *dcc = 324;
    pthread_create(&t3, NULL, threadcode, dcc);
    pthread_join(t2, (void **)&retval2); //Moved line
    pthread_join(t3, (void **)&retval3);
    printf("%s%s%s", retval1, retval2, retval3);

    //Free memory (retval# are memory return by the threads)
    free(dcc);
    free(retval1);
    free(retval2);
    free(retval3);

    return EXIT_SUCCESS;
}

/*
(a) Trace the code to determine the exact terminal output. Given the pthread_join()
calls, there is only one possible output. Also trace all static and dynamically allocated
memory. How many bytes are lost to memory leaks?
(b) Run this code to verify your answers to part (a) above, then fix the memory leaks.
(c) Move the second pthread_join() call to just before the third pthread_join() call, as
shown below. In other words, after the first child thread is joined, the second and third
child threads run in parallel. Draw a diagram showing all possible outputs.
...
pthread_create( &t3, NULL, threadcode, dcc );
pthread_join( t2, (void **)&retval2 );  //(this line moved here)
pthread_join( t3, (void **)&retval3 );
printf( "%s%s%s", retval1, retval2, retval3 );
...
*/

/*
Original Output: 
base 10: 308; base 16: 0x134
base 10: 318; base 16: 0x13e
base 10: 324; base 16: 0x144

Memory leaks: 
- 4 bytes lost in dcc calloc 
- 333 bytes lost in mem realloc in threadcode function

Possible Outputs Due to Moved Line: 
base 10: 308; base 16: 0x134
base 10: 318; base 16: 0x13e
base 10: 324; base 16: 0x144

base 10: 308; base 16: 0x134
base 10: 324; base 16: 0x144
base 10: 324; base 16: 0x144

t2  -> 318 & t3 -> 324
or 
t2 -> 324 & t3 -> 324 (main updates dcc before t2 runs)

*/
