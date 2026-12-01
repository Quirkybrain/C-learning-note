/**
 * @file list.c
 * @author quirkybrain
 * @brief 通用链表的创建入口
 * @version 0.1
 * @date 2026-10-21
 */

#include "list.h"
#include "slist.h"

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