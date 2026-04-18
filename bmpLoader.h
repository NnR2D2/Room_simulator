#ifndef BMPLOADER_H
#define BMPLOADER_H

#ifdef _WIN32
#include <windows.h>
#endif
#include <GLUT/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#pragma pack(push, 1)
struct BMPFileHeader
{
	uint16_t bfType;
	uint32_t bfSize;
	uint16_t bfReserved1;
	uint16_t bfReserved2;
	uint32_t bfOffBits;
};

struct BMPInfoHeader
{
	uint32_t biSize;
	int32_t biWidth;
	int32_t biHeight;
	uint16_t biPlanes;
	uint16_t biBitCount;
	uint32_t biCompression;
	uint32_t biSizeImage;
	int32_t biXPelsPerMeter;
	int32_t biYPelsPerMeter;
	uint32_t biClrUsed;
	uint32_t biClrImportant;
};
#pragma pack(pop)

class BmpLoader
{
private:
	FILE *file;
	int bytesPerPixel;
	bool topDown;
	bool getImageSize();

public:
	unsigned char *data; // Contains Image pixel info.
	int iWidth, iHeight; // Image's Dimentions
	BmpLoader(const char *);
	~BmpLoader();
};

BmpLoader::BmpLoader(const char *filename)
{
	data = NULL;
	file = NULL;
	iWidth = 0;
	iHeight = 0;
	bytesPerPixel = 3;
	topDown = false;

	if (filename == NULL)
	{
		printf("ERROR : BITMAP LOAD - Invalid filename <null>\n");
		return;
	}

	file = fopen(filename, "rb");
	if (file == NULL)
	{
		printf("ERROR : BITMAP LOAD - File not found : File = %s\n", filename);
		return;
	}

	if (!getImageSize())
	{
		printf("ERROR : BITMAP LOAD - Unsupported/corrupt BMP : File = %s\n", filename);
		fclose(file);
		file = NULL;
		return;
	}

	const int rowStride = iWidth * 3;
	const int srcRowStride = iWidth * bytesPerPixel;
	const int paddedRowSize = (rowStride + 3) & (~3);
	const int paddedSrcRowSize = (srcRowStride + 3) & (~3);
	const size_t imageSize = (size_t)iWidth * (size_t)iHeight * 3u;
	data = (unsigned char *)malloc(imageSize);
	if (data == NULL)
	{
		printf("ERROR : BITMAP LOAD - Memory allocation failed : File = %s\n", filename);
		fclose(file);
		file = NULL;
		iWidth = 0;
		iHeight = 0;
		return;
	}

	unsigned char *rowBuffer = (unsigned char *)malloc((size_t)paddedSrcRowSize);
	if (rowBuffer == NULL)
	{
		printf("ERROR : BITMAP LOAD - Row buffer allocation failed : File = %s\n", filename);
		free(data);
		data = NULL;
		fclose(file);
		file = NULL;
		iWidth = 0;
		iHeight = 0;
		return;
	}

	for (int row = 0; row < iHeight; ++row)
	{
		if (fread(rowBuffer, 1, paddedSrcRowSize, file) != (size_t)paddedSrcRowSize)
		{
			printf("ERROR : BITMAP LOAD - Unexpected EOF while reading pixels : File = %s\n", filename);
			free(rowBuffer);
			free(data);
			data = NULL;
			fclose(file);
			file = NULL;
			iWidth = 0;
			iHeight = 0;
			return;
		}

		// OpenGL expects rows starting from bottom. Keep bottom-up BMP as-is,
		// and flip only top-down BMPs.
		const int destRow = topDown ? (iHeight - 1 - row) : row;
		unsigned char *dest = data + (size_t)destRow * (size_t)rowStride;
		for (int col = 0; col < iWidth; ++col)
		{
			const int srcIndex = col * bytesPerPixel;
			const int dstIndex = col * 3;
			// Convert from BGR to RGB while copying.
			dest[dstIndex + 0] = rowBuffer[srcIndex + 2];
			dest[dstIndex + 1] = rowBuffer[srcIndex + 1];
			dest[dstIndex + 2] = rowBuffer[srcIndex + 0];
		}
	}

	free(rowBuffer);
	fclose(file);
	file = NULL;
}

bool BmpLoader::getImageSize()
{
	BMPFileHeader fileHeader;
	BMPInfoHeader infoHeader;

	if (fread(&fileHeader, sizeof(BMPFileHeader), 1, file) != 1)
		return false;
	if (fread(&infoHeader, sizeof(BMPInfoHeader), 1, file) != 1)
		return false;

	// 'BM'
	if (fileHeader.bfType != 0x4D42)
		return false;
	if (infoHeader.biPlanes != 1)
		return false;

	if (infoHeader.biBitCount == 24)
	{
		if (infoHeader.biCompression != 0)
			return false;
		bytesPerPixel = 3;
	}
	else if (infoHeader.biBitCount == 32)
	{
		// Accept BI_RGB (0) and BI_BITFIELDS (3) common in modern BMP exporters.
		if (infoHeader.biCompression != 0 && infoHeader.biCompression != 3)
			return false;
		bytesPerPixel = 4;
	}
	else
		return false;

	if (infoHeader.biWidth <= 0 || infoHeader.biHeight == 0)
		return false;

	iWidth = infoHeader.biWidth;
	topDown = (infoHeader.biHeight < 0);
	iHeight = topDown ? -infoHeader.biHeight : infoHeader.biHeight;

	if (fseek(file, (long)fileHeader.bfOffBits, SEEK_SET) != 0)
		return false;

	return true;
}

BmpLoader::~BmpLoader()
{
	if (data != NULL)
		free(data);
}
#endif // BMPLOADER_H
