#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "list_type.h"

static int int_equals(const void* a, const void* b) {
        return *(const int*)a == *(const int*)b;
}

static int int_copy(void* dst, const void* src) {
        *(int*)dst = *(const int*)src;
        return 1;
}

LIST_TYPE(int, Int, int_equals, int_copy, NULL)

int main(void) {
        List_IntCreateResult created = List_Int_new(SINGLY);
        assert(created.code == LIST_OK && created.list.impl);
        List_Int list = created.list;
        assert(List_Int_pop_front(&list).code == LIST_EMPTY);
        assert(List_Int_pop_back(&list).code == LIST_EMPTY);
        assert(List_Int_get(&list, 0).code == LIST_INDEX_OUT_OF_RANGE);
        assert(List_Int_remove(&list, 0) == LIST_INDEX_OUT_OF_RANGE);
        assert(List_Int_push_back(&list, NULL) == LIST_NULL_ELEM);

        int one = 1, two = 2, three = 3, missing = 9;
        assert(List_Int_push_back(&list, &two) == LIST_OK);
        assert(List_Int_push_front(&list, &one) == LIST_OK);
        assert(List_Int_push_back(&list, &three) == LIST_OK);
        assert(list.impl->size == 3);
        two = 20; /* push 插入的是副本。 */
        List_Int_R_ElemResult got = List_Int_get(&list, 1);
        assert(got.code == LIST_OK && *got.elem == 2);
        List_IntIndexResult found = List_Int_index_of(&list, &three);
        assert(found.code == LIST_OK && found.index == 2);
        assert(List_Int_index_of(&list, &missing).code == LIST_NOT_FOUND);
        assert(List_Int_index_of(&list, NULL).code == LIST_NULL_TARGET);
        assert(List_Int_get(&list, 3).code == LIST_INDEX_OUT_OF_RANGE);

        assert(List_Int_remove(&list, 1) == LIST_OK);
        List_IntElemResult popped = List_Int_pop_back(&list);
        assert(popped.code == LIST_OK && *popped.elem == 3);
        free(popped.elem);
        popped = List_Int_pop_front(&list);
        assert(popped.code == LIST_OK && *popped.elem == 1);
        free(popped.elem);
        assert(list.impl->size == 0);
        /* 清空后再次插入，验证头尾指针恢复。 */
        assert(List_Int_push_back(&list, &one) == LIST_OK);
        assert(List_Int_remove(&list, 0) == LIST_OK);
        assert(List_Int_push_front(&list, &three) == LIST_OK);
        assert(List_Int_destroy(&list) == LIST_OK && !list.impl);
        assert(List_Int_destroy(&list) == LIST_NULL_LIST);
        assert(List_Int_push_front(NULL, &one) == LIST_NULL_LIST);
        puts("test_list: OK");
        return 0;
}
