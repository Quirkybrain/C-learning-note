/**
 * @file list_type.h
 * @author quirkybrain
 * @brief 为指定元素类型生成链表包装接口
 * @version 0.1
 * @date 2026-10-20
 */

#ifndef LIST_TYPE_H_
#define LIST_TYPE_H_


#include "list.h"

/**
 * @brief 为元素类型生成链表包装类型和操作函数
 *
 * 生成的 List_Suffix 独占其 impl 指向的链表，不要通过赋值复制句柄；
 * 使用操作函数时传入句柄地址。new 失败时 impl 为 NULL，destroy 成功后
 * 会将该句柄的 impl 置为 NULL。元素所有权规则与 list.h 中的公开操作一致。
 *
 * @param T 元素类型
 * @param Suffix 生成的类型及函数名后缀
 * @param EqualsFn 元素比较函数
 * @param CopyFn 元素复制函数
 * @param DropFn 元素清理函数
 */
#define LIST_TYPE(T, Suffix, EqualsFn, CopyFn, DropFn)                                  \
                                                                                        \
typedef T List_##Suffix##Value;                                                         \
                                                                                        \
typedef struct {                                                                        \
        List* impl;                                                                     \
} List_##Suffix;                                                                        \
                                                                                        \
typedef struct {                                                                        \
        ListErrorCode code;                                                             \
        List_##Suffix list;                                                             \
} List_##Suffix##CreateResult;                                                          \
                                                                                        \
typedef struct {                                                                        \
        ListErrorCode code;                                                             \
        List_##Suffix##Value* elem;                                                     \
} List_##Suffix##ElemResult;                                                            \
                                                                                        \
typedef struct {                                                                        \
        ListErrorCode code;                                                             \
        const List_##Suffix##Value* elem;                                               \
} List_##Suffix##_R_ElemResult;                                                         \
                                                                                        \
typedef struct {                                                                        \
        ListErrorCode code;                                                             \
        size_t index;                                                                   \
} List_##Suffix##IndexResult;                                                           \
                                                                                        \
static const ListTypeOps ListTypeOps_##Suffix = {                                       \
        .equals = (EqualsFn),                                                           \
        .copy   = (CopyFn),                                                             \
        .drop   = (DropFn)                                                              \
};                                                                                      \
                                                                                        \
static inline List_##Suffix##CreateResult List_##Suffix##_new(                          \
        ListKind kind                                                                   \
) {                                                                                     \
        ListCreateResult result = create_list(                                          \
                kind,                                                                   \
                sizeof(List_##Suffix##Value),                                           \
                &ListTypeOps_##Suffix                                                   \
        );                                                                              \
                                                                                        \
        return (List_##Suffix##CreateResult){                                           \
                .code = result.code,                                                    \
                .list.impl = result.list                                                \
        };                                                                              \
}                                                                                       \
                                                                                        \
static inline ListErrorCode List_##Suffix##_push_front(                                 \
        List_##Suffix* self,                                                            \
        const List_##Suffix##Value* elem                                                \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return LIST_NULL_LIST;                                                  \
        }                                                                               \
        return list_push_front(self->impl, elem);                                       \
}                                                                                       \
                                                                                        \
static inline ListErrorCode List_##Suffix##_push_back(                                  \
        List_##Suffix* self,                                                            \
        const List_##Suffix##Value* elem                                                \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return LIST_NULL_LIST;                                                  \
        }                                                                               \
        return list_push_back(self->impl, elem);                                        \
}                                                                                       \
                                                                                        \
static inline List_##Suffix##ElemResult List_##Suffix##_pop_front(                      \
        List_##Suffix* self                                                             \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return (List_##Suffix##ElemResult){                                     \
                        .code = LIST_NULL_LIST,                                         \
                        .elem = NULL                                                    \
                };                                                                      \
        }                                                                               \
                                                                                        \
        ListElemResult result = list_pop_front(self->impl);                             \
                                                                                        \
        return (List_##Suffix##ElemResult) {                                            \
                .code = result.code,                                                    \
                .elem = result.elem                                                     \
        };                                                                              \
}                                                                                       \
                                                                                        \
static inline List_##Suffix##ElemResult List_##Suffix##_pop_back(                       \
        List_##Suffix* self                                                             \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return (List_##Suffix##ElemResult){                                     \
                        .code = LIST_NULL_LIST,                                         \
                        .elem = NULL                                                    \
                };                                                                      \
        }                                                                               \
                                                                                        \
        ListElemResult result = list_pop_back(self->impl);                              \
        return (List_##Suffix##ElemResult) {                                            \
                .code = result.code,                                                    \
                .elem = result.elem                                                     \
        };                                                                              \
}                                                                                       \
                                                                                        \
static inline ListErrorCode List_##Suffix##_remove(                                     \
        List_##Suffix* self,                                                            \
        const size_t index                                                              \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return LIST_NULL_LIST;                                                  \
        }                                                                               \
                                                                                        \
        return list_remove(self->impl, index);                                          \
}                                                                                       \
                                                                                        \
static inline ListErrorCode List_##Suffix##_destroy(                                    \
        List_##Suffix* self                                                             \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return LIST_NULL_LIST;                                                  \
        }                                                                               \
                                                                                        \
        ListErrorCode code = list_destroy(self->impl);                                  \
        if (code == LIST_OK) {                                                          \
                self->impl = NULL;                                                      \
        }                                                                               \
        return code;                                                                    \
}                                                                                       \
                                                                                        \
static inline List_##Suffix##_R_ElemResult List_##Suffix##_get(                         \
        const List_##Suffix* self,                                                      \
        const size_t index                                                              \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return (List_##Suffix##_R_ElemResult){                                  \
                        .code = LIST_NULL_LIST,                                         \
                        .elem = NULL                                                    \
                };                                                                      \
        }                                                                               \
        R_ListElemResult result = list_get(self->impl, index);                          \
        return (List_##Suffix##_R_ElemResult) {                                         \
                .code = result.code,                                                    \
                .elem = (const List_##Suffix##Value*)result.elem                        \
        };                                                                              \
}                                                                                       \
                                                                                        \
static inline List_##Suffix##IndexResult List_##Suffix##_index_of(                      \
        const List_##Suffix* self,                                                      \
        const List_##Suffix##Value* target                                              \
) {                                                                                     \
        if (!self || !self->impl) {                                                     \
                return (List_##Suffix##IndexResult){                                    \
                        .code = LIST_NULL_LIST,                                         \
                        .index = 0                                                      \
                };                                                                      \
        }                                                                               \
                                                                                        \
        ListIndexResult result = list_index_of(self->impl, target);                     \
        return (List_##Suffix##IndexResult){                                            \
                .code = result.code,                                                    \
                .index = result.index                                                   \
        };                                                                              \
}                                                                                       \

#endif
