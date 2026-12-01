/**
 * @file list_error.h
 * @author quirkybrain
 * @brief 链表操作错误代码
 * @version 0.1
 * @date 2026-11-30
 */

#ifndef LIST_ERROR_H_
#define LIST_ERROR_H_

/**
 * @brief List 错误码
 */
typedef enum {
        LIST_OK,                        /**< 操作成功 */
        LIST_NOT_FOUND,                 /**< 未在表中找到目标 */
        LIST_INVALID_TYPE,              /**< 非法链表类型 */
        LIST_UNSUPPORTED_TYPE,          /**< 当前不支持的链表类型 */
        LIST_INVALID_ELEM_SIZE,         /**< 非法元素大小 */
        LIST_INDEX_OUT_OF_RANGE,        /**< 索引访问越界 */
        LIST_EMPTY,                     /**< 链表是空链表 */
        LIST_NULL_LIST,                 /**< 表指针为空 */
        LIST_NULL_ELEM,                 /**< 元素指针为空 */
        LIST_NULL_TARGET,               /**< 目标指针为空 */
        LIST_NULL_OPS,                  /**< 元素类型操作表指针为空 */
        LIST_NULL_COPY_OP,              /**< 元素复制回调为空 */
        LIST_NULL_EQUALS_OP,            /**< 元素比较回调为空 */
        LIST_NODE_ALLOC_FAILED,         /**< 节点内存分配失败 */
        LIST_ELEM_ALLOC_FAILED,         /**< 元素存储空间分配失败 */
        LIST_OBJECT_ALLOC_FAILED,       /**< 链表对象内存分配失败 */
        LIST_OPS_ALLOC_FAILED,          /**< 元素类型操作表副本分配失败 */
        LIST_ELEM_COPY_FAILED           /**< 元素复制回调执行失败 */
} ListErrorCode;

#endif
