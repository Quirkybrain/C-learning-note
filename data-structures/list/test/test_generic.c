#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "list.h"

static int int_equals(const void* a, const void* b) {
        return *(const int*)a == *(const int*)b;
}

static int int_copy(void* dst, const void* src) {
        *(int*)dst = *(const int*)src;
        return 1;
}

int main(void) {
        int a = 10, b = 20;
        assert(list_push_front(NULL, &a) == LIST_NULL_LIST);
        assert(list_push_back(NULL, &a) == LIST_NULL_LIST);
        assert(list_pop_front(NULL).code == LIST_NULL_LIST);
        assert(list_pop_back(NULL).code == LIST_NULL_LIST);
        assert(list_get(NULL, 0).code == LIST_NULL_LIST);
        assert(list_remove(NULL, 0) == LIST_NULL_LIST);
        assert(list_index_of(NULL, &a).code == LIST_NULL_LIST);
        assert(list_destroy(NULL) == LIST_NULL_LIST);

        ListTypeOps ops = { .equals = int_equals, .copy = int_copy, .drop = NULL };
        ListCreateResult created = create_list(SINGLY, sizeof(int), &ops);
        assert(created.code == LIST_OK && created.list);
        List* list = created.list;
        ops.copy = NULL; /* 创建时复制了回调表。 */
        assert(list_push_front(list, &a) == LIST_OK);
        assert(list_push_back(list, &b) == LIST_OK);
        assert(list_push_front(list, NULL) == LIST_NULL_ELEM);
        R_ListElemResult result = list_get(list, 1);
        assert(result.code == LIST_OK && *(const int*)result.elem == b);
        ListIndexResult found = list_index_of(list, &b);
        assert(found.code == LIST_OK && found.index == 1);
        assert(list_remove(list, 0) == LIST_OK);
        ListElemResult popped = list_pop_front(list);
        assert(popped.code == LIST_OK && *(int*)popped.elem == b);
        free(popped.elem);
        assert(list_pop_back(list).code == LIST_EMPTY);
        assert(list_destroy(list) == LIST_OK);
        puts("test_generic: OK");
        return 0;
}
