#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    void *base_brk = sbrk(0);
    printf("Initial program break : %p\n", base_brk);

    /* Increase heap limit by 4096 bytes */
    if (sbrk(4096) == (void *)-1) {
        perror("sbrk failed");
        return EXIT_FAILURE;
    }
    printf("Break after sbrk(4096): %p\n", sbrk(0));

    /* Allocate dynamic integer array with malloc */
    int len = 300;
    int *data = (int *)malloc(len * sizeof(int));
    if (data == NULL) {
        perror("malloc failed");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < len; i++) {
        data[i] = (i + 1) * 5;
    }

    printf("Allocated %zu bytes at : %p\n", len * sizeof(int), (void *)data);
    printf("Sample data[25]       : %d\n", data[25]);
    printf("Break after malloc()  : %p\n", sbrk(0));

    free(data);
    printf("Heap memory freed.\n");
    return EXIT_SUCCESS;
}
