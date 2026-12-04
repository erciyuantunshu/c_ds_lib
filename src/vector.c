#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct vector
{
    void* data;
    size_t size;
    size_t capacity;
    size_t element_size;
}vector;

vector * vector_create(size_t element_size,size_t initial_capacity)
{
    //给结构体（管家）分配内存
    vector *v=(vector *)malloc(sizeof(vector));
    if (v==NULL)return NULL;

    //给存储仓库分配内存
    v->data=malloc(element_size*initial_capacity);
    if (v->data==NULL){
        //极其重要，如果底层数组分配失效，必须释放管家内存，否则内存泄漏(return后退出这个函数，局部变量*V就销毁了，但是v指向的那块内存还没收回，就没有指针来指向那块内存了，内存就会永远走失)
        free(v);
        return NULL;
    }

    //初始化管家各项数据
    v->size=0;
    v->capacity=initial_capacity;
    v->element_size=element_size;

    return v;
}

void vector_destroy(vector *v)
{
    if (v==NULL)return;//容错处理

    free(v->data);
    v->data=NULL;

    free(v);//此时外部传进来的指针会变成悬空指针，需要手动令其等于NULL
}


int vector_push_back(vector*v,const void*element)//const 保证只读，不改写,void*可以读取泛型数据，比如int或者结构体，都当无类型数据来拷贝
{
    if (v==NULL)return VECTOR_ERROR_NULL;
    if (v->size==v->capacity)   //如果仓库已满，就扩容到原来的两倍
    {
        size_t new_capacity=v->capacity*2;
        void *temp=realloc(v->data,v->element_size*new_capacity);//realloc可能生成一个和原来指针地址不同的指针，所以需要一个变量来暂存
        if (temp==NULL)
        {
            return VECTOR_ERROR_ALLOC;
        }


        v->data=temp;
        v->capacity=new_capacity;//更新容量
    }


    //开始填入数据
    char *target_address=(char *)v->data+(v->size)*(v->element_size);

    //拷贝数据，从element指向的地方，拷贝v->element_size个字节
    memcpy(target_address,element,v->element_size);
    v->size++;

    return VECTOR_SUCCESS;
}


void* vector_get(vector*v,size_t index)//返回泛型数据的地址，用户拿到地址后自己强制转换类型，再解引用，得到数据
{

    if (v==NULL)return NULL;
    if (index>=v->size)return NULL;
    char *target_address=(char *)v->data+index*(v->element_size);
    return target_address;
    
}

size_t vector_size(const vector*v)
{
    if (v==NULL)return 0;
    return v->size;
}


