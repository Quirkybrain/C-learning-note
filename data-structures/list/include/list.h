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
typedef struct ListTypeOps ListTypeOps;
typedef enum ListKind ListKind;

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
 * @brief 按指定结构和元素类型创建 List
 * @param kind 链表结构
 * @param elem_size 单个元素的字节数，必须大于零
 * @param ops 元素类型操作表，必须非空且 copy 和 equals 必须非空
 * @return 创建的链表和错误码的打包结果
 * 
 * @details 操作表会被复制；成功时调用方负责销毁链表，失败时 list 为 NULL。
 */
ListCreateResult create_list(
        ListKind kind,
        size_t elem_size,
        const ListTypeOps* ops
);

/**
 * @brief 移除并返回首元素
 * @param self 有效的链表指针
 * @return 成功时返回 LIST_OK 和元素指针；空链表或空指针返回相应错误码及 NULL。
 * @details 元素所有权转移给调用方；使用后应调用对应的 drop（如有），再释放元素存储空间。
 */
ListElemResult          list_pop_front  (List* self);

/**
 * @brief 移除并返回尾元素
 * @param self 有效的链表指针
 * @return 成功时返回 LIST_OK 和元素指针；空链表或空指针返回相应错误码及 NULL。
 * @details 元素所有权转移给调用方；使用后应调用对应的 drop（如有），再释放元素存储空间。
 */
ListElemResult          list_pop_back   (List* self);

/**
 * @brief 清理链表持有的元素并销毁链表
 * @param self 有效的链表指针
 * @return 成功返回 LIST_OK；空指针返回 LIST_NULL_LIST。
 * @details 成功后所有指向该链表的指针均失效；此函数不会将调用方的指针置为 NULL。
 */
ListErrorCode           list_destroy    (List* self);

/**
 * @brief 在表头插入元素的副本
 * @param self 有效的链表指针
 * @param elem 待复制的元素；原元素仍由调用方管理
 * @return 成功返回 LIST_OK；参数无效、分配失败或复制失败时返回相应错误码。
 * @details 插入失败时链表内容不变。
 */
ListErrorCode           list_push_front (List* self, const void* elem);

/**
 * @brief 在表尾插入元素的副本
 * @param self 有效的链表指针
 * @param elem 待复制的元素；原元素仍由调用方管理
 * @return 成功返回 LIST_OK；参数无效、分配失败或复制失败时返回相应错误码。
 * @details 插入失败时链表内容不变。
 */
ListErrorCode           list_push_back  (List* self, const void* elem);

/**
 * @brief 删除指定位置的元素并清理其资源
 * @param self 有效的链表指针
 * @param index 从零开始的元素索引
 * @return 成功返回 LIST_OK；空指针或索引越界时返回相应错误码。
 */
ListErrorCode           list_remove     (List* self, const size_t index);

/**
 * @brief 读取指定位置的元素
 * @param self 有效的链表指针
 * @param index 从零开始的元素索引
 * @return 成功时返回 LIST_OK 和元素指针；空指针或索引越界时返回相应错误码及 NULL。
 * @details 返回只读借用指针，调用方不能释放；元素删除或链表销毁后失效。
 * 若元素被弹出，其所有权转移给弹出操作的调用方。
 */
R_ListElemResult        list_get        (const List* self, const size_t index);

/**
 * @brief 查找首个与目标相等的元素
 * @param self 有效的链表指针
 * @param target 用于比较的目标元素
 * @return 找到时返回 LIST_OK 和索引；未找到或参数为空时返回相应错误码。
 * @details 仅当状态码为 LIST_OK 时结果中的索引有效。
 */
ListIndexResult         list_index_of   (const List* self, const void* target);

#endif
