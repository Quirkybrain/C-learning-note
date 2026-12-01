/**
 * @file list_internal.h
 * @author quirkybrain
 * @brief 表的内部结构隐藏
 * @version 0.1
 * @date 2026-12-01
 */

#ifndef LIST_INTERNAL_H_
#define LIST_INTERNAL_H_

#include "list.h"

/**
 * @brief List 操作接口
 *
 * push 复制传入元素，原元素仍由调用方管理。
 * pop 移除元素并转移其数据所有权，调用方使用后须调用 drop 并 free。
 * get 返回链表内部元素的只读借用指针，不能由调用方释放；元素被删除或
 * 链表被销毁后该指针失效。pop 移除该元素后，其数据由 pop 的调用方管理。
 * remove 和 destroy 清理并释放仍由链表持有的元素。
 * index_of 找到时返回 target 的 index。
 */
typedef struct ListVtbl {
        ListElemResult          (*pop_front)  (List* self); /**< 弹出首元素 */
        ListElemResult          (*pop_back)   (List* self); /**< 弹出尾元素 */
        ListErrorCode           (*destroy)    (List* self); /**< 销毁链表 */
        ListErrorCode           (*push_front) (List* self, const void* elem); /**< 在表头插入元素 */
        ListErrorCode           (*push_back)  (List* self, const void* elem); /**< 在表尾插入元素 */
        ListErrorCode           (*remove)     (List* self, const size_t index); /**< 删除指定位置的元素 */
        R_ListElemResult        (*get)        (const List* self, const size_t index); /**< 获取指定位置的元素 */
        ListIndexResult         (*index_of)   (const List* self, const void* target); /**< 查找元素位置 */
} ListVtbl;

/**
 * @brief List 实现的公共部分
 */
typedef struct List {
        size_t             elem_size; /**< 单个元素的字节数 */
        size_t             size;      /**< 当前元素个数 */
        const ListVtbl*    vtbl;      /**< 链表操作接口 */
        const ListTypeOps* ops;       /**< 元素类型操作表 */
} List;

/**
 * @brief 创建单链表
 * @param elem_size 单个元素的字节数
 * @param ops 元素类型操作表
 * @return 创建的链表和错误码的打包结果
 */
ListCreateResult slist_create(size_t elem_size, const ListTypeOps* ops);

#endif