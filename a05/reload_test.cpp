#include "Image.h"
#include <iostream>

int main()
{
	Image image;

	if (!image.load("valid_test.pbm") || !image.write("before.ppm"))
	{
		std::cout << "Could not save the starting image.\n";
		return 1;
	}

	if (!image.load("replacement.pbm"))
	{
		std::cout << "Test failed. The valid replacement was rejected.\n";
		return 1;
	}

	if (!image.write("replacement.ppm"))
	{
		std::cout << "Could not save the replacement image.\n";
		return 1;
	}

	return 0;
}
