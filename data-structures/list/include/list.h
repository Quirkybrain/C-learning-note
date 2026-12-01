/**
 * @file list.h
 * @author quirkybrain
 * @brief 链表的通用接口与类型定义
 * @version 0.1
 * @date 2026-10-20
 */

#ifndef LIST_H_
#define LIST_H_


#include <stddef.h>

#include "list_result.h"

typedef struct List List;
typedef struct ListVtbl ListVtbl;
typedef struct ListTypeOps ListTypeOps;
typedef enum ListKind ListKind;

/**
 * @brief 对象类型提供的比较、复制和清理操作
 *
 * equals 相等时返回非零；copy 成功时返回非零，失败时返回零。
 * copy 将 src 复制到已分配的 dst；失败时由 copy 回收已分配的内部资源。
 * drop 可以为 NULL；非空时只清理元素内部资源，不释放 value 本身。
 */
typedef struct ListTypeOps {
        int         (*equals)       (const void* a, const void* b); /**< 比较两个元素 */
        int         (*copy)         (void* dst, const void* src); /**< 复制元素 */
        void        (*drop)         (void* value); /**< 清理元素 */
} ListTypeOps;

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
 * @brief 可选择的 List 结构
 */
typedef enum ListKind {
        SINGLY,         /**< 单链表 */
        DOUBLY,         /**< 双向链表 */
        CIRCULAR,       /**< 循环链表 */
        CIRCULAR_DOUBLY /**< 循环双链表 */
} ListKind;

/**
 * @brief 按指定结构和元素类型创建 List
 * @param kind 链表结构
 * @param elem_size 单个元素的字节数
 * @param ops 元素类型操作表
 * @return 创建的链表和错误码的打包结果
 * 
 * @details 成功时调用方负责销毁链表；失败时 list 为 NULL。
 */
ListCreateResult create_list(
        ListKind kind,
        size_t elem_size,
        const ListTypeOps* ops
);

#endif
