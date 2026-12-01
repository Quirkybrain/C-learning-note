/**
 * @file list.c
 * @author quirkybrain
 * @brief 通用链表的创建入口和操作分发
 * @version 0.1
 * @date 2026-10-21
 */

#include "list_internal.h"

ListCreateResult create_list(
        ListKind kind,
        size_t elem_size,
        const ListTypeOps* ops
) {
        /* 检查元素大小和必需的类型操作并返回相应错误码 */
        if (elem_size == 0) {
                return (ListCreateResult){
                        .code = LIST_INVALID_ELEM_SIZE,
                        .list = NULL};
        }
        if (!ops) {
                return (ListCreateResult){
                        .code = LIST_NULL_OPS,
                        .list = NULL};
        }
        if (!ops->copy) {
                return (ListCreateResult){
                        .code = LIST_NULL_COPY_OP,
                        .list = NULL};
        }
        if (!ops->equals) {
                return (ListCreateResult){
                        .code = LIST_NULL_EQUALS_OP,
                        .list = NULL};
        }

        /* 根据类型选择链表实现 */
        switch (kind) {
        case SINGLY:
                return slist_create(elem_size, ops);
        case DOUBLY:
        case CIRCULAR:
        case CIRCULAR_DOUBLY:
                return (ListCreateResult){
                        .code = LIST_UNSUPPORTED_TYPE,
                        .list = NULL};
        default:
                return (ListCreateResult){LIST_INVALID_TYPE, NULL};
        }
}

ListElemResult list_pop_front (List* self) {
        if (!self) {
                return (ListElemResult){
                        .code = LIST_NULL_LIST,
                        .elem = NULL
                };                  
        }

        return self->vtbl->pop_front(self);
}

ListElemResult list_pop_back (List* self) {
        if (!self) {
                return (ListElemResult){
                        .code = LIST_NULL_LIST,
                        .elem = NULL
                };
        }

        return self->vtbl->pop_back(self);
}

ListErrorCode list_destroy (List* self) {
        if (!self) {
                return LIST_NULL_LIST;
        }

        return self->vtbl->destroy(self);
}

ListErrorCode list_push_front (List* self, const void* elem) { 
        if (!self) {
                return LIST_NULL_LIST;
        }
        return self->vtbl->push_front(self, elem);
}

ListErrorCode list_push_back (List* self, const void* elem) {
        if (!self) {
                return LIST_NULL_LIST;
        }
        return self->vtbl->push_back(self, elem);
}

ListErrorCode list_remove (List* self, const size_t index) {
        if (!self) {
                return LIST_NULL_LIST;
        }

        return self->vtbl->remove(self, index);
}

R_ListElemResult list_get (const List* self, const size_t index) {
        if (!self) {
                return (R_ListElemResult){
                        .code = LIST_NULL_LIST,
                        .elem = NULL
                };
        }
        return self->vtbl->get(self, index);
}

ListIndexResult list_index_of (const List* self, const void* target) {
        if (!self) {
                return (ListIndexResult){
                        .code = LIST_NULL_LIST,
                        .index = 0
                };
        }

        return self->vtbl->index_of(self, target);
}
