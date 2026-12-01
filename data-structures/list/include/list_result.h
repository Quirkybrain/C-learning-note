/**
 * @file list_result.h
 * @author quirkybrain
 * @brief 错误状态码与结果的打包
 * @version 0.1
 * @date 2026-11-30
 */

#ifndef LIST_RESULT_H_
#define LIST_RESULT_H_


#include <stddef.h>

#include "list_error.h"

typedef struct List List;

/**
 * @brief 链表创建结果
 * @details 成功时调用方负责销毁链表；失败时 list 为 NULL。
 */
typedef struct ListCreateResult {
        ListErrorCode code; /**< 创建操作的状态码 */
        List* list;         /**< 创建的链表，仅在 code 为 LIST_OK 时有效 */
} ListCreateResult;

/**
 * @brief 弹出元素的结果
 * @details 成功时元素所有权转移给调用方；使用后须先调用 drop（如有），再释放存储空间。
 * 失败时 elem 为 NULL。
 */
typedef struct ListElemResult {
        ListErrorCode code; /**< 弹出操作的状态码 */
        void* elem;         /**< 弹出的元素，仅在 code 为 LIST_OK 时有效 */
} ListElemResult;

/**
 * @brief 读取元素的结果
 * @details elem 是链表内部元素的只读借用指针，调用方不能释放；元素被删除或
 * 链表被销毁后失效。若元素被弹出，其所有权转移给弹出操作的调用方。
 * 失败时 elem 为 NULL。
 */
typedef struct R_ListElemResult {
        ListErrorCode code; /**< 读取操作的状态码 */
        const void* elem;   /**< 借用的元素，仅在 code 为 LIST_OK 时有效 */
} R_ListElemResult;

/** @brief 元素查找结果 */
typedef struct ListIndexResult {
        ListErrorCode code; /**< 查找操作的状态码 */
        size_t index;       /**< 找到的索引，仅在 code 为 LIST_OK 时有效 */
} ListIndexResult;

#endif
