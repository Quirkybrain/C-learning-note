/**
 * @file slist.h
 * @author quirkybrain
 * @brief 单链表内部操作声明
 * @version 0.1
 * @date 2026-10-21
 */

#ifndef S_LIST_H_
#define S_LIST_H_


#include "list.h"

/** @brief 弹出首元素，数据所有权转移给调用方 */
static  ListElemResult          slist_pop_front  (List* self);
/** @brief 弹出尾元素，数据所有权转移给调用方 */
static  ListElemResult          slist_pop_back   (List* self);
/** @brief 销毁单链表 */
static  ListErrorCode           slist_destroy    (List* self);
/** @brief 在单链表表头插入元素 */
static  ListErrorCode           slist_push_front (List* self, const void* elem);
/** @brief 在单链表表尾插入元素 */
static  ListErrorCode           slist_push_back  (List* self, const void* elem);
/** @brief 删除指定位置的元素 */
static  ListErrorCode           slist_remove     (List* self, const size_t index);
/** @brief 获取指定位置元素的只读借用指针 */
static  R_ListElemResult        slist_get        (const List* self, const size_t index);
/** @brief 查找首个相等元素 */
static  ListIndexResult         slist_index_of   (const List* self, const void* target);

#endif
