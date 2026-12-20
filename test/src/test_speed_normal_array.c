
#undef NDEBUG
#include <assert.h>

#include <malloc.h>
#include <memory.h>
#include <stdio.h>

#define COUNT 1000000
unsigned int array[COUNT];

int main()
{
	for (unsigned int i = 0; i < COUNT; i++)
	{
		array[i] = i;
	}
	for (unsigned int i = 0; i < COUNT-1; i++)
	{
		array[i] = array[i+1];
	}
}
