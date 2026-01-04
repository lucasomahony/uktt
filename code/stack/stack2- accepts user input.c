#include <stdio.h> // This defines the printf()
#include <string.h> // This defines the strcpy()

int function2(int x, int y, char* input_string)
{
	char buffer[16];
	strcpy(buffer, input_string); // string copies until it meets a 0 byte
	return ( x + y );
}

int main(int argc, char* argv[])
{
	if(argc != 2) {
		printf("You must pass an input text into the program. eg. ./progname hello\n");
		return(-1); // leave main with an error code -1
	}
	
	int some_value;
	some_value = function2(10, 20, argv[1]);
	printf("The returned value is %d\n", some_value);
	return 0; // Leave main() gracefully
}
