#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list_type.h"

static int drops;
static int fail_copy;

typedef struct { char* text; } Item;

static int item_equals(const void* a, const void* b) {
        return strcmp(((const Item*)a)->text, ((const Item*)b)->text) == 0;
}

static int item_copy(void* dst, const void* src) {
        Item* out = dst;
        const Item* in = src;
        size_t length = strlen(in->text) + 1;
        out->text = malloc(length);
        if (!out->text) return 0;
        memcpy(out->text, in->text, length);
        if (fail_copy) {
                free(out->text); /* 失败时由 copy 回收内部资源。 */
                return 0;
        }
        return 1;
}

static void item_drop(void* value) {
        free(((Item*)value)->text);
        drops++;
}

LIST_TYPE(Item, Item, item_equals, item_copy, item_drop)

int main(void) {
        List_ItemCreateResult created = List_Item_new(SINGLY);
        assert(created.code == LIST_OK);
        List_Item list = created.list;
        char text[] = "hello";
        Item item = { text };
        assert(List_Item_push_back(&list, &item) == LIST_OK);
        text[0] = 'H';
        List_Item_R_ElemResult got = List_Item_get(&list, 0);
        assert(got.code == LIST_OK && strcmp(got.elem->text, "hello") == 0);
        fail_copy = 1;
        assert(List_Item_push_front(&list, &item) == LIST_ELEM_COPY_FAILED);
        assert(List_Item_get(&list, 1).code == LIST_INDEX_OUT_OF_RANGE && drops == 0);
        fail_copy = 0;
        assert(List_Item_push_front(&list, &item) == LIST_OK);
        assert(List_Item_remove(&list, 0) == LIST_OK && drops == 1);
        List_ItemElemResult popped = List_Item_pop_back(&list);
        assert(popped.code == LIST_OK && drops == 1);
        item_drop(popped.elem);
        free(popped.elem);
        assert(drops == 2);
        assert(List_Item_push_back(&list, &item) == LIST_OK);
        assert(List_Item_destroy(&list) == LIST_OK && drops == 3);
        puts("test_ownership: OK");
        return 0;
}
