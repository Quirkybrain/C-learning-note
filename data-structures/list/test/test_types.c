#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list_type.h"

static int int_equal(const void* a, const void* b) {
        return *(const int*)a == *(const int*)b;
}

static int int_copy(void* dst, const void* src) {
        *(int*)dst = *(const int*)src;
        return 1;
}

static int string_equal(const void* a, const void* b) {
        return strcmp(*(char* const*)a, *(char* const*)b) == 0;
}

static int string_copy(void* dst, const void* src) {
        *(char**)dst = *(char* const*)src;
        return 1;
}

LIST_TYPE(int, Int, int_equal, int_copy, NULL)
LIST_TYPE(char*, Str, string_equal, string_copy, NULL)

int main(void) {
        List_IntCreateResult ints = List_Int_new(SINGLY);
        List_StrCreateResult strings = List_Str_new(SINGLY);
        assert(ints.code == LIST_OK && strings.code == LIST_OK);
        int n = 7;
        char text[] = "hello";
        char* str = text;
        assert(List_Int_push_back(&ints.list, &n) == LIST_OK);
        assert(List_Str_push_back(&strings.list, &str) == LIST_OK);
        List_Str_R_ElemResult got = List_Str_get(&strings.list, 0);
        assert(got.code == LIST_OK && strcmp(*got.elem, "hello") == 0);
        assert(List_Str_index_of(&strings.list, &str).code == LIST_OK);
        List_StrElemResult popped = List_Str_pop_front(&strings.list);
        assert(popped.code == LIST_OK && *popped.elem == text);
        free(popped.elem);
        assert(List_Str_destroy(&strings.list) == LIST_OK);
        assert(List_Int_destroy(&ints.list) == LIST_OK);
        puts("test_types: OK");
        return 0;
}
