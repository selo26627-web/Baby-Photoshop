#include <iostream>
#include <string>

using namespace std;

#include "Image_Class.h" 
void frame() {

	string your_image; 
	cout << "Enter your image: \n";
	cin >> your_image;
	Image image(your_image);

	string your_design;
	cout << "Enter your design: \nornate or simple?\n";
	cin >> your_design;

	cout << "choose frame color : " << endl; 
	cout << "red or green or blue or white or black" << endl;
	string color;
	cin >> color;

	int H, W;
	for (H = 0; H < image.height; H++) {
		for (W = 0; W < image.width; W++) {

			if (your_design == "simple") {

				if (H < 40 || W < 40 || H >= image.height - 40 || W >= image.width - 40) {

					if (color == "red") {
						image(W, H, 0) = 255;
						image(W, H, 1) = 0;
						image(W, H, 2) = 0;
					}
					else if (color == "green") {
						image(W, H, 0) = 0;
						image(W, H, 1) = 255;
						image(W, H, 2) = 0;
					}
					else if (color == "blue") {
						image(W, H, 0) = 0;
						image(W, H, 1) = 0;
						image(W, H, 2) = 255;
					}
					else if (color == "white") {
						image(W, H, 0) = 255;
						image(W, H, 1) = 255;
						image(W, H, 2) = 255;
					}
					else if (color == "black") {
						image(W, H, 0) = 0;
						image(W, H, 1) = 0;
						image(W, H, 2) = 0;
					}
				}
			}

			else if (your_design == "ornate") {

				if (H < 40 || W < 40 || H >= image.height - 40 || W >= image.width - 40) {

					if ((H > 15 && H < 25) || (W > 15 && W < 25) || (H > image.height - 25 && H < image.height - 15) || (W > image.width - 25 && W < image.width - 15)) {
						image(W, H, 0) = 255;
						image(W, H, 1) = 255;
						image(W, H, 2) = 255;
					}

					else {
						if (color == "red") {
							image(W, H, 0) = 255;
							image(W, H, 1) = 0;
							image(W, H, 2) = 0;
						}
						else if (color == "green") {
							image(W, H, 0) = 0;
							image(W, H, 1) = 255;
							image(W, H, 2) = 0;
						}
						else if (color == "blue") {
							image(W, H, 0) = 0;
							image(W, H, 1) = 0;
							image(W, H, 2) = 255;
						}
						else if (color == "white") {
							image(W, H, 0) = 255;
							image(W, H, 1) = 255;
							image(W, H, 2) = 255;
						}
						else if (color == "black") {
							image(W, H, 0) = 0;
							image(W, H, 1) = 0;
							image(W, H, 2) = 0;
						}
					}
				}
			}
		}
	}
}

////Resize

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

#include "Image_Class.h" 

void resize() {
	int new_w, new_h;
	cout << "your new width?\n";
	cout << "your new height?\n";
	cin >> new_w >> new_h;

	Image new_photo(new_w, new_h);

	float w_ratio = (float)image.width / new_w;
	float h_ratio = (float)image.height / new_h;

	for (int H = 0; H < new_h; H++) {
		for (int W = 0; W < new_w; W++) {

			int old_H = (int)(H * h_ratio);
			int old_W = (int)(W * w_ratio);

			new_photo(W, H, 0) = image(old_W, old_H, 0);
			new_photo(W, H, 1) = image(old_W, old_H, 1);
			new_photo(W, H, 2) = image(old_W, old_H, 2);
		}
	}
}

int main() {
	resize();

	return 0;
}

////////////////////////////////////////////////////////

int main() {
	frame();

	return 0;

#include <iostream>
#include <fstream>
#include "image_class.h"

using namespace std;

void loadImage(Image& image)
{
    string filename;

    cout << "Enter image name: ";
    cin >> filename;

    if (filename.substr(filename.size()- 4) ==".jpg" ||
        filename.substr(filename.size()- 4) ==".jpeg" ||
        filename.substr(filename.size()- 4) == ".png"||
        filename.substr(filename.size()- 4) == ".bmp" ||
        filename.substr(filename.size()- 4) == ".tga")
    {
        fstream file(filename);

        if (file)
        {
            file.close();

            image.loadNewImage(filename);

            cout << "Image loaded successfully" << endl;
        }
        else
        {
            cout << "File doesn't exist" << endl;
        }
    }
    else
    {
        cout << "Invalid extension" << endl;
    }
}

//Greyscale
void grayscale(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            int avg = (image(i, j, 0)
                + image(i, j, 1)
                + image(i, j, 2)) / 3;

            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;
        }
    }
}
//flip
void horizontalFlip(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                swap(image(i, j, k),
                    image(image.width - 1 - i, j, k));
            }
        }
    }
}

void verticalFlip(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                swap(image(i, j, k),
                    image(i, image.height - 1 - j, k));
            }
        }
    }

}
