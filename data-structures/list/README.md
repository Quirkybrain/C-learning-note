# 通用链表接口

本目录通过函数表提供统一的链表操作接口，并使用 `LIST_TYPE` 为指定元素类型生成包装函数。目前实现了非循环单链表，其余链表类型保留创建入口。

## 文件结构

| 文件 | 作用 |
| --- | --- |
| [include/list.h](include/list.h) | 不透明链表类型、元素回调和公开操作 |
| [include/list_error.h](include/list_error.h) | 操作状态码 |
| [include/list_result.h](include/list_result.h) | 通用操作的结果类型 |
| [include/list_type.h](include/list_type.h) | 生成带元素类型的包装接口 |
| [src/slist.h](src/slist.h)、[src/slist.c](src/slist.c) | 单链表内部操作、节点与实现 |
| [src/list_internal.h](src/list_internal.h) | 链表内部结构和操作表 |
| [include/container_of.h](include/container_of.h) | 由成员指针获取外层结构体指针 |
| [src/list.c](src/list.c) | 校验创建参数、选择实现和分发公开操作 |
| [test/](test/) | 创建、基本操作及资源管理测试 |
| [Makefile](Makefile) | 编译并运行测试 |

## 接口与实现进度

`List` 是不透明类型，调用方通过 `List*` 和 `list_*` 公开函数操作链表。内部使用 `ListVtbl` 将操作分发到具体实现；单链表的节点和头尾指针由实现维护。也可通过 `LIST_TYPE` 生成带元素类型的包装接口。

- `SINGLY`：支持创建、首尾插入、首尾弹出、按索引删除和读取、查找及销毁。
- `DOUBLY`、`CIRCULAR`、`CIRCULAR_DOUBLY`：暂未实现；参数有效时创建返回 `LIST_UNSUPPORTED_TYPE` 和空链表指针。
- 首尾插入和表头弹出为 `O(1)`；表尾弹出、按索引访问、删除和查找为 `O(n)`。

操作使用 `ListErrorCode` 表示状态：`LIST_OK` 表示成功，其他值表示相应错误。创建、弹出、读取和查找返回包含 `code` 和结果的结构体；只有 `code == LIST_OK` 时结果才有效。所有状态码见 [list_error.h](include/list_error.h)。

`LIST_TYPE` 使用后缀生成类型名，因此同一作用域可以使用不同后缀生成多种元素类型的接口，包括指针类型。每种接口的 `Suffix` 必须不同。

## 元素回调与所有权

创建链表时，元素大小必须大于零，`equals` 和 `copy` 必须提供，`drop` 可以为 `NULL`。创建时链表会复制回调表。

- `equals(a, b)`：元素相等时返回非零。
- `copy(dst, src)`：向已分配的 `dst` 复制元素，成功返回非零；失败返回零，并自行回收复制过程中分配的内部资源。包含指针等资源的类型应按需要实现深拷贝。
- `drop(value)`：清理元素内部资源，不释放 `value` 本身。

`push_front` 和 `push_back` 插入元素的副本，原元素仍由调用方管理。`get` 返回链表内部元素的只读借用指针，调用方不能释放它；元素被删除或链表被销毁后指针失效。若该元素被 `pop`，数据的所有权转移给 `pop` 的调用方。

`pop_front` 和 `pop_back` 移除节点并返回元素数据；调用方使用完后，先调用相应的 `drop`（如需要），再 `free` 返回指针。`remove` 和 `destroy` 则由链表清理并释放它仍持有的元素。`index_of` 找到时返回 `LIST_OK` 和索引，未找到时返回 `LIST_NOT_FOUND`。

包装句柄独占链表，不应通过结构体赋值复制；通过地址传递给包装函数。包装函数的 `destroy` 成功后会将该句柄的 `impl` 置为 `NULL`。直接使用通用接口时，`list_destroy` 不会清空调用方的指针，销毁后该指针不可再使用。

## 使用示例

```c
#include <stdio.h>
#include <stdlib.h>

#include "list_type.h"

static int IntEquals(const void* a, const void* b) {
        return *(const int*)a == *(const int*)b;
}

static int IntCopy(void* dst, const void* src) {
        *(int*)dst = *(const int*)src;
        return 1;
}

LIST_TYPE(int, Int, IntEquals, IntCopy, NULL)

int main(void) {
        List_IntCreateResult created = List_Int_new(SINGLY);
        if (created.code != LIST_OK) return 1;
        List_Int list = created.list;

        int value = 42;
        if (List_Int_push_back(&list, &value) != LIST_OK) {
                List_Int_destroy(&list);
                return 1;
        }

        List_IntIndexResult found = List_Int_index_of(&list, &value);
        if (found.code == LIST_OK) {
                List_Int_R_ElemResult result = List_Int_get(&list, found.index);
                if (result.code == LIST_OK) {
                        printf("index=%zu, value=%d\n", found.index, *result.elem);
                }
        }

        List_IntElemResult popped = List_Int_pop_front(&list);
        if (popped.code == LIST_OK) {
                free(popped.elem); /* int 不需要 drop */
        }
        List_Int_destroy(&list);
        return 0;
}
```

将示例保存为 `data-structures/list/example.c`，在仓库根目录编译运行：

```bash
cc -std=gnu11 -Wall -Wextra -I data-structures/list/include \
  data-structures/list/example.c data-structures/list/src/list.c data-structures/list/src/slist.c \
  -o list-example
./list-example
```

当前 `container_of` 使用 GNU C 扩展，因此使用 `gnu11` 模式。

## 运行测试

在本目录运行：

```bash
make test
make clean  # 删除生成的 build 目录
```

也可在仓库根目录运行 `make -C data-structures/list test`。测试覆盖通用接口与类型包装、创建参数、空链表及索引边界、首尾操作、查找、复制失败、元素资源释放，以及同一作用域中的多种元素类型。
