#include <stdio.h> // This defines the printf()

int function1(int x, int y, int z)
{
	int the_result;
	the_result = x + y + z;
	return the_result;
}

int main(void)
{
	int some_value;
	some_value = function1(10, 20, 30);
	printf("The returned value is %d\n", some_value);
	return 0; // Leave main() gracefully
}
