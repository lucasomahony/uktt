#include <stdio.h> // This defines the printf()
#include <string.h> // This defines the strcpy()

int function2(int x, int y, char* input_string) // the second function of the program, the first explicit function we create if you like.
{
	char buffer[16];
	strcpy(buffer, input_string); // string copies until it meets a 0 byte
	return ( x + y );
}

int function3(void) // the third function. this is never called by main or function2, so it should never be called normally.
{
	printf("!!This function NEVER GETS CALLED!!\n");
	exit(1); // quit the program
}

int main(int argc, char* argv[]) // The first function of the program
{
	if(argc != 2) {
		printf("You must pass an input text into the program. eg. ./progname hello\n");
		return(-1);
	}

	int some_value;
	some_value = function2(10, 20, argv[1]);
	printf("The returned value is %d\n", some_value);
	
	return 0; // Leave main() gracefully
}
