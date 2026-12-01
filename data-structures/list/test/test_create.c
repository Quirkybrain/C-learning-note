#include <assert.h>
#include <stdio.h>

#include "list.h"

static int equals(const void* a, const void* b) { return *(const int*)a == *(const int*)b; }
static int copy(void* dst, const void* src) { *(int*)dst = *(const int*)src; return 1; }

int main(void) {
        ListTypeOps ops = { .equals = equals, .copy = copy, .drop = NULL };
        ListTypeOps no_copy = { .equals = equals };
        ListTypeOps no_equals = { .copy = copy };
        assert(create_list(SINGLY, 0, &ops).code == LIST_INVALID_ELEM_SIZE);
        assert(create_list(SINGLY, sizeof(int), NULL).code == LIST_NULL_OPS);
        assert(create_list(SINGLY, sizeof(int), &no_copy).code == LIST_NULL_COPY_OP);
        assert(create_list(SINGLY, sizeof(int), &no_equals).code == LIST_NULL_EQUALS_OP);
        assert(create_list(DOUBLY, sizeof(int), &ops).code == LIST_UNSUPPORTED_TYPE);
        assert(create_list(CIRCULAR, sizeof(int), &ops).code == LIST_UNSUPPORTED_TYPE);
        assert(create_list(CIRCULAR_DOUBLY, sizeof(int), &ops).code == LIST_UNSUPPORTED_TYPE);
        assert(create_list((ListKind)100, sizeof(int), &ops).code == LIST_INVALID_TYPE);
        puts("test_create: OK");
        return 0;
}
