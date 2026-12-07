#include "Image.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cstring>

Image::Image()
{
	width = 0;
	height = 0;
	pixels = nullptr;
}

Image::~Image()
{
	for (int i = 0; i < height; i++)
	{
		delete[] pixels[i];
	}
	delete[] pixels;
	pixels = nullptr;
}

bool Image::load(const char file[])
{
	std::ifstream inputFile(file);
	if (!inputFile)
	{
		std::cout << "\nFile could not be opened!\n";
		return false;
	}

	char format[3];
	inputFile >> std::setw(3) >> format;

	if (!inputFile || (strcmp(format, "P1") != 0
		&& strcmp(format, "P3") != 0))
	{
		std::cout << "\nUnsupported format.\n";
		return false;
	}

	// new code
	int newWidth = 0;
	int newHeight = 0;

	if (!(inputFile >> newWidth >> newHeight) ||
	newWidth < 1 || newWidth > 1024 ||
	newHeight < 1 || newHeight > 1024)
	{
		std::cout << "\nInvalid image size.\n";
		//width = 0;
		//height = 0;
		return false;
	}

	if (strcmp(format, "P3") == 0)
	{
		int maxVal;
		
		if (!(inputFile >> maxVal) || maxVal != 255)
		{
			std::cout << "\nExpected a maximum channel value of 255.\n";
			//width = 0;
			//height = 0;
			return false;
		}
	}

	Pixel** newPixels = new Pixel*[newHeight];

	for (int row = 0; row < newHeight; row++)
	{
		newPixels[row] = new Pixel[newWidth];
	}

	for (int row = 0; row < newHeight; row++)
	{
		for (int col = 0; col < newWidth; col++)
		{
			Pixel& pixel = newPixels[row][col];

			if (strcmp(format, "P3") == 0)
			{
				inputFile >> pixel.red
					  >> pixel.green
					  >> pixel.blue;
			}
			else
			{
				int value;
				if (inputFile >> value)
				{
					int shade = (value == 0) ? 255 : 0;
					pixel.red = shade;
					pixel.green = shade;
					pixel. blue = shade;
				}
			}

			if (!inputFile)
			{
				std::cout << "\nMissing pixel data.\n";

				for (int i = 0; i < newHeight; i++)
				{
					delete[] newPixels[i];
				}
				delete[] newPixels;

				return false;

		}
	}
}

	
	for (int row = 0; row < height; row++)
	{
		delete[] pixels[row];
	}

		delete[] pixels;

		pixels = newPixels;
		width = newWidth;
		height = newHeight;

	return true;
}

void Image::invert()
{
	for (int row = 0; row < height; row++)
	{
		for (int col = 0; col < width; col++)
		{
			pixels[row][col].red = 255 -pixels[row][col].red;
			pixels[row][col].green = 255 -pixels[row][col].green;
			pixels[row][col].blue = 255 -pixels[row][col].blue;
		}
	}
}

bool Image::write(const char fileName[]) const
{
	std::ofstream outFile(fileName);

	if (!outFile)
	{
		std::cout << "\nFile could not open!\n";
		return false;
	}

	outFile << "P3\n"
	<< width << " " << height << "\n"
	<< "255\n";

	for (int row = 0; row < height; row++)
	{
		for (int col = 0; col < width; col++)
		{
			outFile << pixels[row][col].red << " "
				<< pixels[row][col].green << " "
				<< pixels[row][col].blue << " ";
		}
		
		outFile << '\n';
	}
	
	return true;
}

void Image::grayScale()
{
	for (int row = 0; row < height; row++)
	{
		for (int col = 0; col < width; col++)
		{
			int avg = (pixels[row][col].red
				+ pixels[row][col].green
				+ pixels[row][col].blue) / 3;

			pixels[row][col].red = avg;
			pixels[row][col].green = avg;
			pixels[row][col].blue = avg;
		}
	}

}
