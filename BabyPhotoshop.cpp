// Baby Photoshop
// @FCAI
// CS213 - Object Oriented Programming
// Assignment 1
//              DR.Mohamed ElRamly
// Team Members: Jana Tarek, Salma Sayed, Youssef Amir, Malak Ahmed
//Team IDs: 20250156, 20250283, 20250757, 20250837
//-------------------------------------------------------
// This program applies different image-processing filters
// and allows the user to load, modify, and save images.
//-------------------------------------------------------


//MENU

#include <iostream>
using namespace std;
#include "Image_Class.h"
Image current_image;
string current_image_filename;
int Menu(){
    int options;
    cout<<"1-Load a new image: "<<endl;
    cout<<"choose filter: "<<endl;
    cout<<"2-Filter 1: Grayscale Conversion"<<endl;
    cout<<"3-Filter 2: Black and White"<<endl;
    cout<<"4-Filter 3: Invert Image"<<endl;
    cout<<"5-Filter 4: Adding a Frame to the Picture"<<endl;
    cout<<"6-Filter 5: Flip Image"<<endl;
    cout<<"7-Filter 6: Rotate Image"<<endl;
    cout<<"8-Filter 7: Darken and Lighten Image"<<endl;
    cout<<"9-Filter 8: Resizing Images"<<endl;
    cout<<"10-Save"<<endl;
    cout<<"11-Exit"<<endl;
    cout<<endl;
    cout<<"Enter Your Option"<<endl;
    cin>>options;
    return options;
}
//Save
void Save(){
    string user_input;
    string new_name;
    cout<<"Do you want change image name?: "<<endl;
    cin>>user_input;
    if(user_input == "yes"){
        cout<<"Enter new name: "<<endl;
        cin>>new_name;
        current_image_filename = new_name;
    }
   current_image.saveImage(current_image_filename);
}
//-------------------------------------------------------------
//BlackANDWhite Filter
//-------------------------------------------------------------
void BlackAndWhite(Image &image){
    int row;
    int col;
    for(row = 0; row < image.height; row++){
        for(col = 0; col < image.width; col++){
            int R = image.getPixel(row, col, 0);
            int G = image.getPixel(row, col, 1);
            int B = image.getPixel(row, col, 2);

            int AVG = (R + G + B)/3;
            int threshold = 128;
            if(AVG >= threshold){
                image.setPixel(row, col, 0, 255);
                image.setPixel(row, col, 1, 255);
                image.setPixel(row, col, 2, 255);
            }else{
                image.setPixel(row, col, 0, 0);
                image.setPixel(row, col, 1, 0);
                image.setPixel(row, col, 2, 0);
            }
        }
    }
}
//-----------------------------------------------------
//Rotate Filter
//-----------------------------------------------------
void RotateImage(Image &image)
{
    int Rotate;
    int newWidth, newHeight;
    cout<<"Enter Image rotation: "<<endl;
    cin>>Rotate;
    if(Rotate == 90){
        newWidth = image.height;
        newHeight = image.width;
    }else if(Rotate == 180){
        newWidth = image.width;
        newHeight = image.height;
    }else if(Rotate == 270){
        newWidth = image.height;
        newHeight = image.width;
    }
    Image NEW_image(newWidth, newHeight);

    for(int y = 0; y < image.height; y++){
        for(int x = 0; x < image.width; x++){


            if(Rotate == 90){

                NEW_image.setPixel(image.height - 1 - y, x, 0 , image.getPixel(y, x, 0));
                NEW_image.setPixel(image.height - 1 - y, x, 1 , image.getPixel(y, x, 1));
                NEW_image.setPixel(image.height - 1 - y, x, 2, image.getPixel(y, x, 2));
            }else if(Rotate == 180){

                NEW_image.setPixel(image.width - 1 - x, image.height - 1 - y, 0 , image.getPixel(y, x, 0));
                NEW_image.setPixel(image.width - 1 - x, image.height - 1 - y, 1 , image.getPixel(y, x, 1));
                NEW_image.setPixel(image.width - 1 - x, image.height - 1 - y, 2, image.getPixel(y, x, 2));
            }else if(Rotate == 270){
                NEW_image.setPixel(y, image.width - 1 - x, 0 , image.getPixel(y, x, 0));
                NEW_image.setPixel(y, image.width - 1 - x, 1 , image.getPixel(y, x, 1));
                NEW_image.setPixel(y, image.width - 1 - x, 2, image.getPixel(y, x, 2));
            }
        }
    }
    image = NEW_image;
}
int main() {
   Menu();{
       int options;
       cin>>options;
       switch(options) {
               case 1:
               BlackAndWhite(current_image);
               break;
               case 2:
               RotateImage(current_image);
               break;
               default:
               Save();
               break;
           }


       }


   }


#include <iostream>
#include <string>

using namespace std;

#include "Image_Class.h" 
void frame() {

	string your_image; 
	cout << "Enter your image: \n";
	cin >> your_image;
	Image image(your_image);

	string your_design; // 7ot sortak ya 3oyony
	cout << "Enter your design: \nornate or simple?\n";
	cin >> your_design;

	cout << "choose frame color : " << endl; // 7ot el color eli enta 3ayzo
	cout << "red or green or blue or white or black" << endl;
	string color;
	cin >> color;

	int H, W; ////ba5aleh y3ady 3ala kol pixel bel tol w 3ard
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
	cout << "asamy srotak eh 3a4an a3melaha save ? \n";
	string new_frame;
	cin >> new_frame;
	image.saveImage(new_frame);
}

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