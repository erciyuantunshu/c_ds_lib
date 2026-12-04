#ifndef VECTOR_H
#define VECTOR_H


#include <stddef.h>

//用不透明的指针隐藏内部结构，这是一种优秀的C语言封装习惯
typedef struct vector vector;

//统一错误码
#define VECTOR_SUCCESS 0
#define VECTOR_ERROR_NULL -1
#define VECTOR_ERROR_ALLOC -2

//创建与销毁
vector * vector_create(size_t elem_size,size_t initial_capacity);//申请两块内存
void vector_destroy(vector* v);//安全释放

//核心操作
int vector_push_back(vector*v,const void*element);//扩容并向数组填入元素
void* vector_get(vector*v,size_t index);
size_t vector_size(const vector*v);

#endif //VECTOR_H
 
