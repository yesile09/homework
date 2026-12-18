#include "stdio.h"
#include "stdlib.h"
int main(){
	int c=10;
	int *pa = &c;
	int y;
	printf("%i, %p\n", *pa,(int*)pa);
	int *arr =(int*)malloc(c*sizeof(int));
	printf("Введите элементы массива(10)\n");
	for(int i =0; i<c;i++){
		scanf("%d\n",y);
		*(arr+i)=y;
	}
	printf("ARR");
	for(int i=0;i<c;i++){
		printf("%d, %p",*(arr+i), (int*)(arr+i));
	}
	return 0;
}
