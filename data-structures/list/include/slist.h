/**
 * @file slist.h
 * @author quirkybrain
 * @brief 单链表的节点、结构和操作声明
 * @version 0.1
 * @date 2026-10-21
 */

#ifndef S_LIST_H_
#define S_LIST_H_


#include "list.h"

/**
 * @brief 节点保存元素数据及下一个节点的位置
 */
typedef struct SNode {
        void*         data; /**< 元素数据 */
        struct SNode* next; /**< 下一个节点 */
} SNode;

/**
 * @brief 单链表在通用接口之外保存头尾节点
 * @details 空链表的 head、tail 均为 NULL；非空时 tail->next 为 NULL。
 */
typedef struct SList {
        List   base; /**< 通用链表接口 */
        SNode* head; /**< 头节点 */
        SNode* tail; /**< 尾节点 */
} SList;

/** @brief 弹出首元素，数据所有权转移给调用方 */
ListElemResult          slist_pop_front  (List* self);
/** @brief 弹出尾元素，数据所有权转移给调用方 */
ListElemResult          slist_pop_back   (List* self);
/** @brief 销毁单链表 */
ListErrorCode           slist_destroy    (List* self);
/** @brief 在单链表表头插入元素 */
ListErrorCode           slist_push_front (List* self, const void* elem);
/** @brief 在单链表表尾插入元素 */
ListErrorCode           slist_push_back  (List* self, const void* elem);
/** @brief 删除指定位置的元素 */
ListErrorCode           slist_remove     (List* self, const size_t index);
/** @brief 获取指定位置元素的只读借用指针 */
R_ListElemResult        slist_get        (const List* self, const size_t index);
/** @brief 查找首个相等元素 */
ListIndexResult         slist_index_of   (const List* self, const void* target);

/**
 * @brief 创建单链表
 * @param elem_size 单个元素的字节数
 * @param ops 元素类型操作表
 * @return 创建的链表和错误码的打包结果
 */
ListCreateResult slist_create(size_t elem_size, const ListTypeOps* ops);

#endif
