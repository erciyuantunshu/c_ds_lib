#include <stdio.h>
#include "vector.h"


int main()
{
    vector *v=vector_create(sizeof(int),2);
    int a=10,b=20,c=30;
    vector_push_back(v,&a);
    vector_push_back(v,&b);
    vector_push_back(v,&c);

    printf("当前元素个数：%zu\n",vector_size(v));

    for (size_t i=0;i<vector_size(v);i++)
    {
        void*addr=vector_get(v,i);
        int value=*(int *)addr;
        printf("第%zu个元素是%d\n",i,value);
    }

    vector_destroy(v);
    return 0;
}