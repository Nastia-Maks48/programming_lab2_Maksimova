#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    
    char cmd[32];
    int32_t x, y;
    int32_t result;
    uint32_t k;

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            scanf("%d", &x);
            avlset_insert(set, x);
        } 
        else if (strcmp(cmd, "DELETE") == 0) {
            scanf("%d", &x);
            avlset_delete(set, x);
        } 
        else if (strcmp(cmd, "EXISTS") == 0) {
            scanf("%d", &x);
            if (avlset_exists(set, x)) printf("true\n");
            else printf("false\n");
        } 
        else if (strcmp(cmd, "NEXT") == 0) {
            scanf("%d", &x);
            if (avlset_next(set, x, &result)) printf("%d\n", result);
            else printf("none\n");
        } 
        else if (strcmp(cmd, "PREV") == 0) {
            scanf("%d", &x);
            if (avlset_prev(set, x, &result)) printf("%d\n", result);
            else printf("none\n");
        } 
        else if (strcmp(cmd, "KTH") == 0) {
            scanf("%u", &k);
            if (avlset_kth(set, k, &result)) printf("%d\n", result);
            else printf("none\n");
        } 
        else if (strcmp(cmd, "RANK") == 0) {
            scanf("%d", &x);
            printf("%u\n", avlset_rank(set, x));
        } 
        else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            scanf("%d %d", &x, &y);
            printf("%u\n", avlset_range_count(set, x, y));
        } 
        else if (strcmp(cmd, "RANGE_SUM") == 0) {
            scanf("%d %d", &x, &y);
            printf("%" PRId64 "\n", avlset_range_sum(set, x, y));
        }
        else if (strcmp(cmd, "DELETE_RANGE") == 0) {
            scanf("%d %d", &x, &y);
        }
    }
    
    avlset_destroy(set);
    return EXIT_SUCCESS;
}