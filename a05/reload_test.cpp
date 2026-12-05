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

	if (image.load("invalid_size.pbm"))
	{
		std::cout << "Test failed. The image with invalid dimensions was accepted.\n";
		return 1;
	}

	if (!image.write("after.ppm"))
	{
		std::cout << "Could not save the image after the failed load.\n";
		return 1;
	}

	return 0;
}
