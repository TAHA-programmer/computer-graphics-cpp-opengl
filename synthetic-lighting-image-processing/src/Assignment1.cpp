#include<iostream>
#include<fstream>
#include<string>

//structure for handling PPM Image data
struct PPMImage {
	std::string magicNo;
	int width; 
	int height; 
	int maxValCol;
	unsigned char** red; 
	unsigned char** green;
	unsigned char** blue;
};

//structure for handling Gray-Scale Image data
struct GrayScaleImage {
	int width;
	int height;
	std::string magicNo;
	int maxValCol;
	unsigned char** gray;//because it only has one gray shade
};

//function for reading PPM Image from given images
void ReadImage(const std::string&FileName, PPMImage& img) {
	//opening the file in binary mode
	std::ifstream file(FileName, std::ios::binary);

	//checking whether the file is opened or not 
	if (!file.is_open())
	{
		std::cout << "Error in opening the file " << FileName << std::endl;
		return;
	}
	else 
	{
		std::cout << "Image read successfully" << std::endl;

		//reading the Image Header part

		//reading the magic number which is on first line 
		std::getline(file, img.magicNo);

		//checking if magic number is P6 or not
		if (img.magicNo != "P6")
		{
			std::cout << "Un-Supported File extension format, expected is P6, we got " << img.magicNo << std::endl;
			return;
		}

		//skip comment line started with #
		std::string comment;
		while (std::getline(file, comment)) {
			//skip line starting with '#'
			if (comment[0] == '#') {
				continue;
			}

			//if the line contains width, height, break the loop
			break;
		}

		//reading width, space seperated height
		size_t space = comment.find(' ');
		if (space == std::string::npos) {
			std::cout << "Error in reading width and height" << std::endl;
			return;
		}

		img.width = std::stoi(comment.substr(0, space));
		img.height = std::stoi(comment.substr(space + 1));

		//reading the next line for max color value
		std::getline(file, comment);
		img.maxValCol = std::stoi(comment);

		//reading the Image Data part 

		//allocating memory by using method of declaring 2-D matrix 
		img.red = new unsigned char* [img.height];
		img.green = new unsigned char* [img.height];
		img.blue = new unsigned char* [img.height];
		for (int i = 0; i < img.height; i++)
		{
			img.red[i] = new unsigned char[img.width];
			img.green[i] = new unsigned char[img.width];
			img.blue[i] = new unsigned char[img.width];
		}

		//reading red ,green, blue part of the pixel and converting them from unsigned char* to char* because file.read accepts char* buffer
		for (int i = 0; i < img.height; i++)
		{
			for (int j = 0; j < img.width; j++)
			{
				file.read(reinterpret_cast<char*>(&img.red[i][j]), 1);
				file.read(reinterpret_cast<char*>(&img.green[i][j]), 1);
				file.read(reinterpret_cast<char*>(&img.blue[i][j]), 1);
			}
		}
	}
	//closing the file
	file.close();
}

//function for writing PPM Images
void WriteImage(const std::string& FileName, PPMImage& img)
{
	std::ofstream file(FileName, std::ios::binary);
	if (!file.is_open())
	{
		std::cout << "Error in opening the file " << FileName << std::endl;
		return;
	}
	else
	{
		std::cout << "Image write successfully" << std::endl;
		
		//writing the Image Header part
		file << img.magicNo << std::endl;
		file << img.width << " " << img.height << std::endl;
		file << img.maxValCol << std::endl;

		//writing the Image Data part
		//writing red ,green, blue part of the pixel and converting them from unsigned char* to const char* because file.write accepts char* buffer
		for (int i = 0; i < img.height; i++)
		{
			for (int j = 0; j < img.width; j++)
			{
				file.write(reinterpret_cast<const char*>(&img.red[i][j]), 1);
				file.write(reinterpret_cast<const char*>(&img.green[i][j]), 1);
				file.write(reinterpret_cast<const char*>(&img.blue[i][j]), 1);
			}
		}
	}

	//closing the file
	file.close();
}

//function for writing Gray-Scale-Images
void WriteGrayImage(const std::string& FileName, GrayScaleImage& gray) {
	std::ofstream file(FileName, std::ios::binary);
	if (!file.is_open())
	{
		std::cout << "Error in opening the file " << FileName << std::endl;
		return;
	}
	else
	{
		std::cout << "Image write successfully" << std::endl;
		//writing the image header part
		file << gray.magicNo << std::endl;
		file << gray.width << " " << gray.height << std::endl;
		file << gray.maxValCol << std::endl;

		//writing the image data part
		//writing gray part of the pixel and converting them from unsigned char* to const char* because file.write accepts char* buffer
		for (int i = 0; i < gray.height; i++)
		{
			for (int j = 0; j < gray.width; j++)
			{
				file.write(reinterpret_cast<const char*>(&gray.gray[i][j]), 1);
			}
		}
	}

	//closing the file
	file.close();
}

//function for deallocating dynamic character arrays of PPMImages
void FreeMemory(PPMImage& img)
{
	if (img.red != nullptr)
	{
		for (int i = 0; i < img.height; i++)
			delete[]img.red[i];
		delete[] img.red;
	}

	if (img.green != nullptr)
	{
		for (int i = 0; i < img.height; i++)
			delete[]img.green[i];
		delete[] img.green;
	}

	for (int i = 0; i < img.height; i++)
		delete[]img.blue[i];
	delete[] img.blue;
}

//function for deallocating dynamic character array of Gray-Scale-Image
void FreeGrayMemory(GrayScaleImage& grayImg) 
{
	if (grayImg.gray != nullptr)
	{
		for (int i = 0; i < grayImg.height; i++)
		{
			delete[] grayImg.gray[i];
		}
		delete[] grayImg.gray;
	}
}

//Functions for image manipulation 
//Negative Image
void NegativeImg(PPMImage& actual, PPMImage& negative) {
	//copying the actual header part of the image to the negative header part of the image
	negative.magicNo = actual.magicNo;
	negative.width = actual.width;
	negative.height = actual.height;
	negative.maxValCol = actual.maxValCol;

	//allocating memory for negative image by using method of declaring 2-D matrix
	negative.red = new unsigned char* [negative.height];
	negative.green = new unsigned char* [negative.height];
	negative.blue = new unsigned char* [negative.height];
	for (int i = 0; i < negative.height; i++) {
		negative.red[i] = new unsigned char[negative.width];
		negative.green[i] = new unsigned char[negative.width];
		negative.blue[i] = new unsigned char[negative.width];
	}

	//creating the Negative Image by subtracting max color value of actual image with its respective RGB parts
	for (int i = 0; i < negative.height; i++)
	{
		for (int j = 0; j < negative.width; j++)
		{
			//if max value color is less than the actual RGB color then we use max function for that so that it doesn't have negative values
			negative.red[i][j] = std::max(0, actual.maxValCol - actual.red[i][j]);
			negative.green[i][j] = std::max(0, actual.maxValCol - actual.green[i][j]);
			negative.blue[i][j] = std::max(0, actual.maxValCol - actual.blue[i][j]);
		}
	}
}
 
//ambient-left or ambient-right from this function
void ReducingAmbient(PPMImage& selected, PPMImage& ambient)
{
	//Subtracting ambient light from left-light-lamp and storing the result in the left-light-lamp
	for (int i = 0; i < selected.height; i++)
	{
		for (int j = 0; j < selected.width; j++)
		{
			//as the value doesnt go below 0, i am using a max function 
			selected.red[i][j] = std::max(0, static_cast<int>(selected.red[i][j]) - static_cast<int>(ambient.red[i][j]));
			selected.green[i][j] = std::max(0, static_cast<int>(selected.green[i][j]) - static_cast<int>(ambient.green[i][j]));
			selected.blue[i][j] = std::max(0, static_cast<int>(selected.blue[i][j]) - static_cast<int>(ambient.blue[i][j]));
		}
	}
}

//Gray-scale Image
void MakingGrayScaleImg(PPMImage& color, GrayScaleImage& grayImg)
{
	//copying width,height and max value color of color image to gray image
	grayImg.width = color.width;
	grayImg.height = color.height;
	grayImg.maxValCol = color.maxValCol;
	
	grayImg.magicNo = "P5";//magic number is P5 of gray image

	//allocating memory by using method of declaring 2-D matrix 
	grayImg.gray = new unsigned char* [grayImg.height];
	for (int i = 0; i < grayImg.height; i++)
	{
		grayImg.gray[i] = new unsigned char[grayImg.width];
	}

	//now converting color image to gray scale image by calculating the average of RGB parts of every pixel
	for (int i = 0; i < grayImg.height; i++)
	{
		//usage of static_cast unsigned char are two reasons. (i) static_cast is to prevent from converting to int or float because of average
		//(ii) also ensures safety of conversions  
		for (int j = 0; j < grayImg.width; j++)
		{
			grayImg.gray[i][j] = static_cast<unsigned char>(static_cast<unsigned char>(color.red[i][j]) +
				static_cast<unsigned char>(color.green[i][j]) +
				static_cast<unsigned char>(color.blue[i][j]) / 3);
		}
	}
}

//Color manipulation
//making red color function by setting green and blue 0
void MakingRedImage(PPMImage& actual, PPMImage& redImg)
{
	//copying the header part of actual image to red image
	redImg.magicNo = actual.magicNo;
	redImg.width = actual.width;
	redImg.height = actual.height;
	redImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	redImg.red = new unsigned char* [redImg.height];
	redImg.green = new unsigned char* [redImg.height];
	redImg.blue = new unsigned char* [redImg.height];
	for (int i = 0; i < redImg.height; i++) {
		redImg.red[i] = new unsigned char[redImg.width];
		redImg.green[i] = new unsigned char[redImg.width];
		redImg.blue[i] = new unsigned char[redImg.width];
	}

	//creating red image by doing green and blue 0
	for (int i = 0; i < redImg.height; i++)
	{
		for (int j = 0; j < redImg.width; j++)
		{
			redImg.red[i][j] = actual.red[i][j];
			redImg.green[i][j] = 0;
			redImg.blue[i][j] = 0;
		}
	}
}

//making green color function by setting red and blue 0
void MakingGreenImage(PPMImage& actual, PPMImage& greenImg)
{
	//copying the header part of actual image to red image
	greenImg.magicNo = actual.magicNo;
	greenImg.width = actual.width;
	greenImg.height = actual.height;
	greenImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	greenImg.red = new unsigned char* [greenImg.height];
	greenImg.green = new unsigned char* [greenImg.height];
	greenImg.blue = new unsigned char* [greenImg.height];
	for (int i = 0; i < greenImg.height; i++) {
		greenImg.red[i] = new unsigned char[greenImg.width];
		greenImg.green[i] = new unsigned char[greenImg.width];
		greenImg.blue[i] = new unsigned char[greenImg.width];
	}

	//creating green image by doing red and blue 0
	for (int i = 0; i < greenImg.height; i++)
	{
		for (int j = 0; j < greenImg.width; j++)
		{
			greenImg.red[i][j] = 0;
			greenImg.green[i][j] = actual.green[i][j];
			greenImg.blue[i][j] = 0;
		}
	}
}

//making blue color function by setting red and green 0
void MakingBlueImage(PPMImage& actual, PPMImage& blueImg)
{
	//copying the header part of actual image to blue image
	blueImg.magicNo = actual.magicNo;
	blueImg.width = actual.width;
	blueImg.height = actual.height;
	blueImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	blueImg.red = new unsigned char* [blueImg.height];
	blueImg.green = new unsigned char* [blueImg.height];
	blueImg.blue = new unsigned char* [blueImg.height];
	for (int i = 0; i < blueImg.height; i++) {
		blueImg.red[i] = new unsigned char[blueImg.width];
		blueImg.green[i] = new unsigned char[blueImg.width];
		blueImg.blue[i] = new unsigned char[blueImg.width];
	}

	//creating blue image by doing red and green 0
	for (int i = 0; i < blueImg.height; i++)
	{
		for (int j = 0; j < blueImg.width; j++)
		{
			blueImg.red[i][j] = 0;
			blueImg.green[i][j] = 0;
			blueImg.blue[i][j] = actual.blue[i][j];
		}
	}
}

//making yellow color function with combination of red and green
void MakingYellowImage(PPMImage& actual, PPMImage& yellowImg)
{
	//copying the header part of actual image to yellow image
	yellowImg.magicNo = actual.magicNo;
	yellowImg.width = actual.width;
	yellowImg.height = actual.height;
	yellowImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	yellowImg.red = new unsigned char* [yellowImg.height];
	yellowImg.green = new unsigned char* [yellowImg.height];
	yellowImg.blue = new unsigned char* [yellowImg.height];
	for (int i = 0; i < yellowImg.height; i++) {
		yellowImg.red[i] = new unsigned char[yellowImg.width];
		yellowImg.green[i] = new unsigned char[yellowImg.width];
		yellowImg.blue[i] = new unsigned char[yellowImg.width];
	}

	//creating yellow image by combination red and green 
	for (int i = 0; i < yellowImg.height; i++)
	{
		for (int j = 0; j < yellowImg.width; j++)
		{
			yellowImg.red[i][j] = actual.red[i][j];
			yellowImg.green[i][j] = actual.green[i][j];
			yellowImg.blue[i][j] = 0;
		}
	}
}

//making cyan color function with combination of blue and green
void MakingCyanImage(PPMImage& actual, PPMImage& cyanImg)
{
	//copying the header part of actual image to cyan image
	cyanImg.magicNo = actual.magicNo;
	cyanImg.width = actual.width;
	cyanImg.height = actual.height;
	cyanImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	cyanImg.red = new unsigned char* [cyanImg.height];
	cyanImg.green = new unsigned char* [cyanImg.height];
	cyanImg.blue = new unsigned char* [cyanImg.height];
	for (int i = 0; i < cyanImg.height; i++) {
		cyanImg.red[i] = new unsigned char[cyanImg.width];
		cyanImg.green[i] = new unsigned char[cyanImg.width];
		cyanImg.blue[i] = new unsigned char[cyanImg.width];
	}

	//creating cyan image by combination blue and green 
	for (int i = 0; i < cyanImg.height; i++)
	{
		for (int j = 0; j < cyanImg.width; j++)
		{
			cyanImg.red[i][j] = 0;
			cyanImg.green[i][j] = actual.green[i][j];
			cyanImg.blue[i][j] = actual.blue[i][j];
		}
	}
}

//making magenta color function with combination of red and blue
void MakingMagentaImage(PPMImage& actual, PPMImage& magentaImg)
{
	//copying the header part of actual image to magenta image
	magentaImg.magicNo = actual.magicNo;
	magentaImg.width = actual.width;
	magentaImg.height = actual.height;
	magentaImg.maxValCol = actual.maxValCol;

	//allocating memory by using method of declaring 2-D matrix 
	magentaImg.red = new unsigned char* [magentaImg.height];
	magentaImg.green = new unsigned char* [magentaImg.height];
	magentaImg.blue = new unsigned char* [magentaImg.height];
	for (int i = 0; i < magentaImg.height; i++) {
		magentaImg.red[i] = new unsigned char[magentaImg.width];
		magentaImg.green[i] = new unsigned char[magentaImg.width];
		magentaImg.blue[i] = new unsigned char[magentaImg.width];
	}

	//creating magenta image by combination red and blue 
	for (int i = 0; i < magentaImg.height; i++)
	{
		for (int j = 0; j < magentaImg.width; j++)
		{
			magentaImg.red[i][j] = actual.red[i][j];
			magentaImg.green[i][j] = 0;
			magentaImg.blue[i][j] = actual.blue[i][j];
		}
	}
}

//Morphing (combination of two images)
void MakingMorphImage(PPMImage& img1, PPMImage& img2, PPMImage& combo)
{
	//for morphing we have to ensure that both images have same resolutions
	if (img1.width != img2.width || img1.height != img2.height)
	{
		std::cout << "Both images have not the same resolutions, so morphing can't be applied" << std::endl;
		return;
	}
	else
	{
		//copying the header part of any image to combo image 
		combo.magicNo = img1.magicNo;
		combo.width = img1.width;
		combo.height = img1.height;
		combo.maxValCol = img1.maxValCol;

		//allocating memory for morphing image by using method of declaring 2-D matrix
		combo.red = new unsigned char* [combo.height];
		combo.green = new unsigned char* [combo.height];
		combo.blue = new unsigned char* [combo.height];
		for (int i = 0; i < combo.height; i++)
		{
			combo.red[i] = new unsigned char[combo.width];
			combo.green[i] = new unsigned char[combo.width];
			combo.blue[i] = new unsigned char[combo.width];
		}

		//now declaring alpha for morphing the two images
		float alpha = 0.0;//alpha lies between 0 - 1.0
		int count = 1;//for counting the images when morph images are saved
		while (alpha <= 1.0)
		{
			//apply morphing by the given equation
			for (int i = 0; i < combo.height; i++)
			{
				for (int j = 0; j < combo.width; j++)
				{
					combo.red[i][j] = static_cast<unsigned char>(alpha * img1.red[i][j] + (1 - alpha) * img2.red[i][j]);
					combo.green[i][j] = static_cast<unsigned char>(alpha * img1.green[i][j] + (1 - alpha) * img2.green[i][j]);
					combo.blue[i][j] = static_cast<unsigned char>(alpha * img1.blue[i][j] + (1 - alpha) * img2.blue[i][j]);
				}
			}

			//writing the morphing images
			//it is used to display the name of image file like combo_1.ppm
			std::string FileName = "combo_" + std::to_string(count) + ".ppm";
			WriteImage(FileName, combo);
			std::cout << "image saved as " << FileName << std::endl;
			alpha = alpha + 0.01;
			count = count + 1;
		}
	}
}

//main function
int main()
{
	//asking file name from the user
	PPMImage img1, negativeImg, ambientImg, desiredColImg, morphImg, img2;
	GrayScaleImage grayImg;
	std::string ReadFileName, WriteFileName, ReadAmbFile, ReadSecFileName;
	std::cout << "Enter File Name which you want to read(no space seperated) :";
	std::cin >> ReadFileName;

	//reading the file name which is enetered by the user in img1 object of PPMImage struct
	ReadImage(ReadFileName, img1);

	//starting with Menu Driven Interface
	int choice;
	do 
	{
		std::cout << "MENU" << std::endl;
		std::cout << "----------------------------------------------------" << std::endl;
		std::cout << "Press 1 for Negative of the Image:" << std::endl;
		std::cout << "Press 2 for Ambient to be subtracted from Left Lamp:" << std::endl;
		std::cout << "Press 3 for Ambient to be subtracted from Right Lamp:" << std::endl;
		std::cout << "Press 4 for Gray-Scale Image:" << std::endl;
		std::cout << "Press 5 for Red Color Image:" << std::endl;
		std::cout << "Press 6 for Green Color Image:" << std::endl;
		std::cout << "Press 7 for Blue Color Image:" << std::endl;
		std::cout << "Press 8 for Yellow Color Image:" << std::endl;
		std::cout << "Press 9 for Cyan Color Image:" << std::endl;
		std::cout << "Press 10 for Magenta Color Image:" << std::endl;
		std::cout << "Press 11 for Morphing of Two Images:" << std::endl;
		std::cout << "----------------------------------------------------" << std::endl;
		std::cin >> choice;
		switch (choice) 
		{
		case 1:
			std::cout << "You have selected the choice to make Negative of the Image:" << std::endl;
			NegativeImg(img1, negativeImg);//function call for making negative image
			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, negativeImg);//function for writing the negative image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(negativeImg);
			break;

		case 2:
			std::cout << "You have selected the choice for ambient to be subtracted from Left Lamp:" << std::endl;
			std::cout << "Enter File Name which you want to read for ambient image(no space seperated) :";
			std::cin >> ReadAmbFile;
			ReadImage(ReadAmbFile, ambientImg);

			ReducingAmbient(img1, ambientImg);//function for reducing the ambient from Left lamp image
			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, img1);//function for writing the reducing ambient image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(ambientImg);
			break;

		case 3:
			std::cout << "You have selected the choice for ambient to be subtracted from Right Lamp:" << std::endl;
			std::cout << "Enter File Name which you want to read for ambient image(no space seperated) :";
			std::cin >> ReadAmbFile;
			ReadImage(ReadAmbFile, ambientImg);

			ReducingAmbient(img1, ambientImg);//function for reducing the ambient from Right lamp image
			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, img1);//function for writing the reducing ambient image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(ambientImg);
			break;

		case 4:
			std::cout << "You have selected the choice for making a Gray-Scale Image:" << std::endl;
			MakingGrayScaleImg(img1, grayImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .pgm):";
			std::cin >> WriteFileName;
			WriteGrayImage(WriteFileName, grayImg);//function for writing the gray-scale image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeGrayMemory(grayImg);
			break;
			
		case 5:
			std::cout << "You have selected the choice for making a Red Color Image:" << std::endl;
			MakingRedImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Red Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 6:
			std::cout << "You have selected the choice for making a Green Color Image:" << std::endl;
			MakingGreenImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Green Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 7:
			std::cout << "You have selected the choice for making a Blue Color Image:" << std::endl;
			MakingBlueImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Blue Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 8:
			std::cout << "You have selected the choice for making a Yellow Color Image:" << std::endl;
			MakingYellowImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Yellow Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 9:
			std::cout << "You have selected the choice for making a Cyan Color Image:" << std::endl;
			MakingCyanImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Cyan Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 10:
			std::cout << "You have selected the choice for making a Magenta Color Image:" << std::endl;
			MakingMagentaImage(img1, desiredColImg);

			std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
			std::cin >> WriteFileName;
			WriteImage(WriteFileName, desiredColImg);//function for writing the Magenta Color image in the provided file name by the user
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(desiredColImg);
			break;

		case 11:
			std::cout << "You have selected the choice for Morphing Two Images:" << std::endl;
			std::cout << "Enter Second File Name which you want to read for morphing(no space seperated) :";
			std::cin >> ReadSecFileName;
			ReadImage(ReadSecFileName, img2);//reading the second image 

			MakingMorphImage(img1, img2, morphImg);//calling the morph function
			//deallocate the dynamic memory
			FreeMemory(img1);
			FreeMemory(img2);
			FreeMemory(morphImg);
			break;

		default:
			break;
		}
		//for invalid press
		while (!(choice == 1 || choice == 2 || choice == 3 || choice == 4 || choice == 5 || choice == 6 || choice == 7 || choice == 8 || choice == 9 || choice == 10 || choice == 11))
		{
			std::cout << "Invalid Choice\nPress again:";
			std::cin >> choice;
			switch (choice)
			{
			case 1:
				std::cout << "You have selected the choice to make Negative of the Image:" << std::endl;
				NegativeImg(img1, negativeImg);//function call for negative image
				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, negativeImg);//function for writing the negative image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(negativeImg);
				break;

			case 2:
				std::cout << "You have selected the choice for ambient to be subtracted from Left Lamp:" << std::endl;
				std::cout << "Enter File Name which you want to read for ambient image(no space seperated) :";
				std::cin >> ReadAmbFile;
				ReadImage(ReadAmbFile, ambientImg);

				ReducingAmbient(img1, ambientImg);//function for reducing the ambient from Left lamp image
				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, img1);//function for writing the reducing ambient image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(ambientImg);
				break;

			case 3:
				std::cout << "You have selected the choice for ambient to be subtracted from Right Lamp:" << std::endl;
				std::cout << "Enter File Name which you want to read for ambient image(no space seperated) :";
				std::cin >> ReadAmbFile;
				ReadImage(ReadAmbFile, ambientImg);

				ReducingAmbient(img1, ambientImg);//function for reducing the ambient from Right lamp image
				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, img1);//function for writing the reducing ambient image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(ambientImg);
				break;

			case 4:
				std::cout << "You have selected the choice for making a Gray-Scale Image:" << std::endl;
				MakingGrayScaleImg(img1, grayImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .pgm):";
				std::cin >> WriteFileName;
				WriteGrayImage(WriteFileName, grayImg);//function for writing the gray-scale image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeGrayMemory(grayImg);
				break;

			case 5:
				std::cout << "You have selected the choice for making a Red Color Image:" << std::endl;
				MakingRedImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Red Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 6:
				std::cout << "You have selected the choice for making a Green Color Image:" << std::endl;
				MakingGreenImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Green Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 7:
				std::cout << "You have selected the choice for making a Blue Color Image:" << std::endl;
				MakingBlueImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Blue Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 8:
				std::cout << "You have selected the choice for making a Yellow Color Image:" << std::endl;
				MakingYellowImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Yellow Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 9:
				std::cout << "You have selected the choice for making a Cyan Color Image:" << std::endl;
				MakingCyanImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Cyan Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 10:
				std::cout << "You have selected the choice for making a Magenta Color Image:" << std::endl;
				MakingMagentaImage(img1, desiredColImg);

				std::cout << "Enter name of the file in which you want to write (no spaces, provide extension as .ppm):";
				std::cin >> WriteFileName;
				WriteImage(WriteFileName, desiredColImg);//function for writing the Magenta Color image in the provided file name by the user
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(desiredColImg);
				break;

			case 11:
				std::cout << "You have selected the choice for Morphing Two Images:" << std::endl;
				std::cout << "Enter Second File Name which you want to read for morphing(no space seperated) :";
				std::cin >> ReadSecFileName;
				ReadImage(ReadSecFileName, img2);//reading the second image 

				MakingMorphImage(img1, img2, morphImg);//calling the morph function
				//deallocate the dynamic memory
				FreeMemory(img1);
				FreeMemory(img2);
				FreeMemory(morphImg);
				break;

			default:
				break;
			}
		}
	} while (!(choice > 0 || choice <= 10));
	
	return 0;
}