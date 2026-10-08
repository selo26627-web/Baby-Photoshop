/// Baby Photoshop
// @FCAI
// CS213 - Object Oriented Programming
// Assignment 1 - Part 1 (8 Filters)
// Section: Saturday S5, S6
// DR. Mohamed ElRamly
//
// Team Members: Jana Tarek, Salma Sayed, Youssef Amir, Malak Ahmed
// Team IDs: 20250156, 20250283, 20250757, 20250837
//
// Responsibilities:
// Jana Tarek: Filter 1, 5, Load Function
// Salma Sayed: Filter 2, 6, Menu, Save, Exit, Main
// Youssef Amir: Filter 3, 7
// Malak Ahmed: Filter 4, 8
//-----------------------------------------------------------------------------------------------------------------------

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#include "Image_Class.h"


Image current_image;
string current_image_filename;


//-------------------------------------------------------------
// Load Image
//-------------------------------------------------------------
void loadImage(Image& image)
{
    string filename;

    cout << "Enter image name: ";
    cin >> filename;

    if (filename.size() >= 4 &&
        (filename.substr(filename.size() - 4) == ".jpg" ||
         filename.substr(filename.size() - 4) == ".png" ||
         filename.substr(filename.size() - 4) == ".bmp" ||
         filename.substr(filename.size() - 4) == ".tga" ||
         (filename.size() >= 5 &&
          filename.substr(filename.size() - 5) == ".jpeg")))
    {
        fstream file(filename);

        if (file)
        {
            file.close();

            image.loadNewImage(filename);
            current_image_filename = filename;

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
//-------------------------------------------------------------
// Filter 1 - Grayscale Conversion
//-------------------------------------------------------------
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


//-------------------------------------------------------------
// Filter 2 - Black and White
//-------------------------------------------------------------
void BlackAndWhite(Image& image)
{
    int x;
    int y;
    for (y = 0; y < image.height; y++)
    {
        for (x = 0; x < image.width; x++)
        {
            int R = image.getPixel(x, y, 0);
            int G = image.getPixel(x, y, 1);
            int B = image.getPixel(x, y, 2);

            int AVG = (R + G + B) / 3;
            int threshold = 128;

            if (AVG >= threshold)
            {
                image.setPixel(x, y, 0, 255);
                image.setPixel(x, y, 1, 255);
                image.setPixel(x, y, 2, 255);
            }
            else
            {
                image.setPixel(x, y, 0, 0);
                image.setPixel(x, y, 1, 0);
                image.setPixel(x, y, 2, 0);
            }
        }
    }
}


//-------------------------------------------------------------
// Filter 3 - Invert Image
//-------------------------------------------------------------
void image_invert(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
}


//-------------------------------------------------------------
// Filter 4 - Adding a Frame
//-------------------------------------------------------------
void frame(Image& image)
{
    string your_design;

    cout << "Enter your design: " << endl;
    cout << "ornate or simple?" << endl;
    cin >> your_design;

    cout << "Choose frame color: " << endl;
    cout << "red or green or blue or white or black" << endl;

    string color;
    cin >> color;

    int H, W;

    for (H = 0; H < image.height; H++)
    {
        for (W = 0; W < image.width; W++)
        {
            if (your_design == "simple")
            {
                if (H < 40 || W < 40 ||
                    H >= image.height - 40 ||
                    W >= image.width - 40)
                {
                    if (color == "red")
                    {
                        image(W, H, 0) = 255;
                        image(W, H, 1) = 0;
                        image(W, H, 2) = 0;
                    }
                    else if (color == "green")
                    {
                        image(W, H, 0) = 0;
                        image(W, H, 1) = 255;
                        image(W, H, 2) = 0;
                    }
                    else if (color == "blue")
                    {
                        image(W, H, 0) = 0;
                        image(W, H, 1) = 0;
                        image(W, H, 2) = 255;
                    }
                    else if (color == "white")
                    {
                        image(W, H, 0) = 255;
                        image(W, H, 1) = 255;
                        image(W, H, 2) = 255;
                    }
                    else if (color == "black")
                    {
                        image(W, H, 0) = 0;
                        image(W, H, 1) = 0;
                        image(W, H, 2) = 0;
                    }
                }
            }

            else if (your_design == "ornate")
            {
                if (H < 40 || W < 40 ||
                    H >= image.height - 40 ||
                    W >= image.width - 40)
                {
                    if ((H > 15 && H < 25) ||
                        (W > 15 && W < 25) ||
                        (H > image.height - 25 &&
                         H < image.height - 15) ||
                        (W > image.width - 25 &&
                         W < image.width - 15))
                    {
                        image(W, H, 0) = 255;
                        image(W, H, 1) = 255;
                        image(W, H, 2) = 255;
                    }
                    else
                    {
                        if (color == "red")
                        {
                            image(W, H, 0) = 255;
                            image(W, H, 1) = 0;
                            image(W, H, 2) = 0;
                        }
                        else if (color == "green")
                        {
                            image(W, H, 0) = 0;
                            image(W, H, 1) = 255;
                            image(W, H, 2) = 0;
                        }
                        else if (color == "blue")
                        {
                            image(W, H, 0) = 0;
                            image(W, H, 1) = 0;
                            image(W, H, 2) = 255;
                        }
                        else if (color == "white")
                        {
                            image(W, H, 0) = 255;
                            image(W, H, 1) = 255;
                            image(W, H, 2) = 255;
                        }
                        else if (color == "black")
                        {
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

//--------------------------------------------
//Filter5 - Flip Filters
//--------------------------------------------
void horizontalFlip(Image& image)
{
    for (int i = 0; i < image.width / 2; i++)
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
        for (int j = 0; j < image.height / 2; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                swap(image(i, j, k),
                     image(i, image.height - 1 - j, k));
            }
        }
    }
}
void FlipImage(Image& image)
{
    int choice;

    cout << "1- Horizontal Flip" << endl;
    cout << "2- Vertical Flip" << endl;
    cout << "Enter your option: ";
    cin >> choice;

    if (choice == 1)
    {
        horizontalFlip(image);
    }
    else if (choice == 2)
    {
        verticalFlip(image);
    }
    else
    {
        cout << "Invalid option." << endl;
    }
}
//-------------------------------------------------------------
// Filter 6 - Rotate Image
//-------------------------------------------------------------
void RotateImage(Image& image)
{
    int Rotate;
    int newWidth, newHeight;

    cout << "Enter Image rotation: " << endl;
    cin >> Rotate;

    if (Rotate == 90)
    {
        newWidth = image.height;
        newHeight = image.width;
    }
    else if (Rotate == 180)
    {
        newWidth = image.width;
        newHeight = image.height;
    }
    else if (Rotate == 270)
    {
        newWidth = image.height;
        newHeight = image.width;
    }
    else
    {
        cout << "Invalid rotation." << endl;
        return;
    }
    Image NEW_image(newWidth, newHeight);

    for (int y = 0; y < image.height; y++)
    {
        for (int x = 0; x < image.width; x++)
        {
            for (int channel = 0; channel < 3; channel++)
            {
                if (Rotate == 90)
                {
                    NEW_image.setPixel(
                        image.height - 1 - y,
                        x,
                        channel,
                        image.getPixel(x, y, channel)
                    );
                }
                else if (Rotate == 180)
                {
                    NEW_image.setPixel(
                        image.width - 1 - x,
                        image.height - 1 - y,
                        channel,
                        image.getPixel(x, y, channel)
                    );
                }
                else if (Rotate == 270)
                {
                    NEW_image.setPixel(
                        y,
                        image.width - 1 - x,
                        channel,
                        image.getPixel(x, y, channel)
                    );
                }
            }
        }
    }

    image = NEW_image;
}

//-------------------------------------------------------------
// Filter 7 - Darken and Lighten
//-------------------------------------------------------------
void lighten(Image& image)
void lighten(Image &image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                int value = image(i, j, k) * 1.5;

                if (value > 255)
                    value = 255;

                image(i, j, k) = value;
            }
        }
    }
}

void darken(Image& image)
void darken(Image &image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                int value = image(i, j, k) * 0.5;

                image(i, j, k) = value;
            }
        }
    }
}

void Darken_Lighten(Image& image)
{
    int choice;

    cout << "1- Darken " << endl;
    cout << "2- Lighten " << endl;
    cout << "Enter your option: ";
    cin >> choice;

    if (choice == 1)
    {
        darken(image);
    }
    else if (choice == 2)
    {
        lighten(image);
    }
    else
    {
        cout << "Invalid option." << endl;
    }
}
//-------------------------------------------------------------
// Filter 8 - Resize
//-------------------------------------------------------------
void Resize(Image& image) {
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
//-------------------------------------------------------------
// Filter 9 - 
//-------------------------------------------------------------

//-------------------------------------------------------------
// Filter 10 - Image Edges
//-------------------------------------------------------------
void ImageEdges(Image& image) {
    
    grayscale(image); 
    
   int threshold = 30; 
   Image original = image;
   for (int x = 0; x < image.width; x++) { 
       for (int y = 0; y < image.height;y++) { 
           int current_pixel = original.getPixel(x, y, 0); 
           int right_pixel; 
           int down_pixel; 
           if ((x + 1) < image.width && (y + 1) < image.height)
           { right_pixel = original.getPixel(x + 1, y, 0);
           down_pixel = original.getPixel(x, y + 1, 0); 

           int pixel_subtraction = current_pixel - right_pixel; pixel_subtraction = abs(pixel_subtraction); 
           int pixel_subtraction2 = current_pixel - down_pixel; pixel_subtraction2 = abs(pixel_subtraction2);
           
           if (pixel_subtraction > threshold || pixel_subtraction2 > threshold)
           { image.setPixel(x, y, 0, 0); image.setPixel(x, y, 1, 0); image.setPixel(x, y, 2, 0); } 
           else { image.setPixel(x, y, 0, 255); image.setPixel(x, y, 1, 255); image.setPixel(x, y, 2, 255);
           } 


           } 
       }
   }
}

// Filter 11 - blur

// Filter 12 - sharpen

//Filter 13 - emboss

void Darken_Lighten(Image &image)
{
    int choice;

    cout << "1- Darken " << endl;
    cout << "2- Lighten " << endl;
    cout << "Enter your option: ";
    cin >> choice;

    if (choice == 1)
    {
        darken(image);
    }
    else if (choice == 2)
    {
        lighten(image);
    }
    else
    {
        cout << "Invalid option." << endl;
    }
}
//-------------------------------------------------------------
// Filter 8 - Resize
//-------------------------------------------------------------

//-------------------------------------------------------------
// Menu
//-------------------------------------------------------------
int Menu()
{
    int options;
	cout << "choose filter: " << endl;

    cout << "1- Filter 1: Grayscale Conversion" << endl;
    cout << "2- Filter 2: Black and White" << endl;
    cout << "3- Filter 3: Invert Image" << endl;
    cout << "4- Filter 4: Adding a Frame to the Picture" << endl;
    cout << "5- Filter 5: Flip Image" << endl;
    cout << "6- Filter 6: Rotate Image" << endl;
    cout << "7- Filter 7: Darken and Lighten Image" << endl;
    cout << "8- Filter 8: Resizing Images" << endl;
    cout << "9- Save" << endl;
    cout << "10- Exit" << endl;
    cout << endl;

	cout << "Enter Your Option" << endl;
    cin >> options;

//-------------------------------------------------------------
// Filter 14 - TV Filter
//-------------------------------------------------------------
void Old_TV(Image& image) {

    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {
            for (int k = 0; k < 3; k++) {
                if (y % 2 == 0) {
                    int Pixel = image.getPixel(x, y, k);
                    image.setPixel(x, y, k, Pixel - (Pixel * 0.4));
                }
            }
        }
    }
}

//filter 15 

//filter 16


//filter 17
// 
//-------------------------------------------------------------
//Filter 18 - Oil painting
//-------------------------------------------------------------
void OilPainting(Image& image) {

    Image original = image;

    int choice;
    cout << "Choose brush size:\n";
    cout << "1. Small Brush\n";
    cout << "2. Large Brush\n";
    cin >> choice;

    int radius;

    if (choice == 1)
        radius = 1;
    else
        radius = 3;

    int levels = 10;

    for (int x = 0; x < image.width; x++) {
        for (int y = 0; y < image.height; y++) {

            int count[10] = { 0 };
            int sumR[10] = { 0 };
            int sumG[10] = { 0 };
            int sumB[10] = { 0 };

            for (int dx = -radius; dx <= radius; dx++) {
                for (int dy = -radius; dy <= radius; dy++) {

                    int nx = x + dx;
                    int ny = y + dy;

                    if (nx >= 0 && nx < image.width &&
                        ny >= 0 && ny < image.height) {

                        int r = original.getPixel(nx, ny, 0);
                        int g = original.getPixel(nx, ny, 1);
                        int b = original.getPixel(nx, ny, 2);

                        int intensity = (r + g + b) / 3;

                        int level = intensity * levels / 256;

                        if (level >= levels)
                            level = levels - 1;

                        count[level]++;

                        sumR[level] += r;
                        sumG[level] += g;
                        sumB[level] += b;
                    }
                }
            }

            int bestLevel = 0;

            for (int i = 1; i < levels; i++) {
                if (count[i] > count[bestLevel])
                    bestLevel = i;
            }

            int newR = sumR[bestLevel] / count[bestLevel];
            int newG = sumG[bestLevel] / count[bestLevel];
            int newB = sumB[bestLevel] / count[bestLevel];

            image.setPixel(x, y, 0, newR);
            image.setPixel(x, y, 1, newG);
            image.setPixel(x, y, 2, newB);
        }
    }
}

//-------------------------------------------------------------
// Menu
//-------------------------------------------------------------
int Menu()
{
    int options;
    cout << "choose filter: " << endl;

    cout << "1- Filter 1: Grayscale Conversion" << endl;
    cout << "2- Filter 2: Black and White" << endl;
    cout << "3- Filter 3: Invert Image" << endl;
    cout << "4- Filter 4: Adding a Frame to the Picture" << endl;
    cout << "5- Filter 5: Flip Image" << endl;
    cout << "6- Filter 6: Rotate Image" << endl;
    cout << "7- Filter 7: Darken and Lighten Image" << endl;
    cout << "8- Filter 8: Resizing Images" << endl;
    cout << "9- Save" << endl;
    cout << "10- Exit" << endl;
    cout << endl;

    cout << "Enter Your Option" << endl;
    cin >> options;

    return options;
}

//-------------------------------------------------------------
// Save
//-------------------------------------------------------------
void Save()
{
    string user_input;
    string new_name;

    cout << "Do you want change image name? (yes/no): ";
    cin >> user_input;

    if (user_input == "yes")
    {
        cout << "Enter new name: ";
        cin >> new_name;

        current_image_filename = new_name;
    }
    current_image.saveImage(current_image_filename);
    cout << "Saving as: " << current_image_filename << endl;
    cout << "Image saved successfully." << endl;
}

//Exit
void Exit() {
    cout << "Do you want save before exit" << endl;
    string user;
    cin >> user;
    if (user == "Yes") {
        Save();
    }
}

//-------------------------------------------------------------
// Main
//-------------------------------------------------------------
int main()
{
    bool exit = false;
    int options;

    loadImage(current_image);

    do
    {
        options = Menu();

        switch (options)
        {
        case 1:
            grayscale(current_image);
            break;

        case 2:
            BlackAndWhite(current_image);
            break;

        case 3:
            image_invert(current_image);
            break;

        case 4:
            frame(current_image);
            break;

        case 5:
            FlipImage(current_image);
            break;

        case 6:
            RotateImage(current_image);
            break;

        case 7:
            Darken_Lighten(current_image);
            break;

        case 8:
            Resize(current_image);
            break;

        case 9:
			//filter 9 is not implemented yet
            break;
		case 10:
			ImageEdges(current_image);
			break;
		case 11:
			//filter 11 is not implemented yet
			break;
		case 12:
			//filter 12 is not implemented yet
            break;
		case 13:
			//filter 13 is not implemented yet
			break;
		case 14:
			Old_TV(current_image);
            break;
        case 15:
            Save();
            break;

        case 16:
            Exit();
            exit = true;
            break;

        default:
            cout << "Invalid option" << endl;
        }

    } while (exit == false);
    return options;
}

//-------------------------------------------------------------
// Save
//-------------------------------------------------------------
void Save()
{
    string user_input;
    string new_name;

    cout << "Do you want change image name? (yes/no): ";
    cin >> user_input;

    if (user_input == "yes")
    {
        cout << "Enter new name: ";
        cin >> new_name;

        current_image_filename = new_name;
    }
    current_image.saveImage(current_image_filename);
    cout << "Saving as: " << current_image_filename << endl;
    cout << "Image saved successfully." << endl;
}

//Exit
void Exit() {
    cout<<"Do you want save before exit"<<endl;
    string user;
    cin>>user;
    if (user == "Yes") {
        Save();
    }
}

//-------------------------------------------------------------
// Main
//-------------------------------------------------------------
int main()
{
    bool exit = false;
    int options;

    loadImage(current_image);

    do
    {
        options = Menu();

        switch(options)
        {
            case 1:
                grayscale(current_image);
                break;

            case 2:
                BlackAndWhite(current_image);
                break;

            case 3:
                image_invert(current_image);
                break;

            case 4:
                frame(current_image);
                break;

            case 5:
                FlipImage(current_image);
                break;

            case 6:
                RotateImage(current_image);
                break;

            case 7:
                Darken_Lighten(current_image);
                break;

            case 8:
                // Resize
                break;

            case 9:
                Save();
                break;

            case 10:
                Exit();
                exit = true;
                break;

            default:
                cout << "Invalid option" << endl;
        }

    } while(exit == false);

    return 0;
}
