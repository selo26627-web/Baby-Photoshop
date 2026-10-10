/// Baby Photoshop
// @FCAI
// CS213 - Object Oriented Programming
// Assignment 1 - Part 2
// Section: Thursday S7,S8
// DR. Mohamed ElRamly
//
// Team Members: Jana Tarek, Salma Sayed, Youssef Amir, Malak Ahmed
// Team IDs: 20250156, 20250283, 20250757, 20250837
//
// Work Diagram:
//
// Jana Tarek:
// Filter 1 - Grayscale Conversion
// Filter 5 - Flip Image
// Filter 9 - Merge Images
// Filter 13 - Fix Sunlight
// Filter 17 - Skew
// Filter 18 - Oil Painting
// Load Function
// Main
//
// Salma Sayed:
// Filter 2 - Black and White
// Filter 6 - Rotate Image
// Filter 10 - Detect Image Edges
// Filter 14 - Old TV
// Filter 17 - Skew
// Filter 18 - Oil Painting
// Menu
// Save
// Exit
// Main
//
// Youssef Amir:
// Filter 3 - Invert Image
// Filter 7 - Darken and Lighten Image
// Filter 11 - Crop Image
// Filter 15 - Purple / Wano Night
// Main
// 
// Malak Ahmed:
// Filter 4 - Adding a Frame
// Filter 8 - Resize Image
// Filter 12 - Blur Image
// Filter 16 - Infrared
// Main
//-----------------------------------------------------------------------------------------------------------------------
//Video Demo Link: 
//Shared Document Link:
//-----------------------------------------------------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

using namespace std;

#include "Image_Class.h"


Image current_image;
string current_image_filename;


//-------------------------------------------------------------
// Load Image - Jana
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
// Filter 1 - Grayscale Conversion - Jana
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
// Filter 2 - Black and White - Salma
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
// Filter 3 - Invert Image - Youssef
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
// Filter 4 - Adding a Frame - Malak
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


//-------------------------------------------------------------
// Filter 5 - Flip Image - Jana
//-------------------------------------------------------------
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
// Filter 6 - Rotate Image - Salma
//-------------------------------------------------------------
void RotateImage(Image& image)
{
    int Rotate;
    int newWidth, newHeight;

    cout << "Enter Image rotation: ";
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
// Filter 7 - Darken and Lighten Image - Youssef
//-------------------------------------------------------------
void lighten(Image& image)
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

    cout << "1- Darken" << endl;
    cout << "2- Lighten" << endl;
    cout << "Enter your option: ";
    cin >> choice;

    if (choice == 1)
        darken(image);
    else if (choice == 2)
        lighten(image);
    else
        cout << "Invalid option." << endl;
}


//-------------------------------------------------------------
// Filter 8 - Resize Image - Malak
//-------------------------------------------------------------
void Resize(Image& image, int new_w, int new_h)
{
    if (new_w <= 0 || new_h <= 0)
    {
        cout << "Invalid dimensions." << endl;
        return;
    }

    Image new_photo(new_w, new_h);

    float w_ratio = (float)image.width / new_w;
    float h_ratio = (float)image.height / new_h;

    for (int H = 0; H < new_h; H++)
    {
        for (int W = 0; W < new_w; W++)
        {
            int old_H = (int)(H * h_ratio);
            int old_W = (int)(W * w_ratio);

            if (old_H >= image.height)
                old_H = image.height - 1;

            if (old_W >= image.width)
                old_W = image.width - 1;

            for (int c = 0; c < 3; c++)
            {
                new_photo(W, H, c) =
                    image(old_W, old_H, c);
            }
        }
    }

    image = new_photo;
}


void ResizeMenu(Image& image)
{
    int new_w, new_h;

    cout << "Enter your new width: ";
    cin >> new_w;

    cout << "Enter your new height: ";
    cin >> new_h;

    Resize(image, new_w, new_h);
}


//-------------------------------------------------------------
// Filter 9 - Merge Images - Jana
//-------------------------------------------------------------
void Merge(Image& image1, Image& image2)
{
    int choice;
    int width, height;

    cout << "1. Resize both images first then merge" << endl;
    cout << "2. Merge the common area" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        width = max(image1.width, image2.width);
        height = max(image1.height, image2.height);

        Resize(image1, width, height);
        Resize(image2, width, height);
    }
    else if (choice == 2)
    {
        width = min(image1.width, image2.width);
        height = min(image1.height, image2.height);
    }
    else
    {
        cout << "Invalid choice." << endl;
        return;
    }

    Image merged_photo(width, height);

    for (int H = 0; H < height; H++)
    {
        for (int W = 0; W < width; W++)
        {
            for (int c = 0; c < 3; c++)
            {
                merged_photo(W, H, c) =
                    (image1(W, H, c) +
                        image2(W, H, c)) / 2;
            }
        }
    }

    image1 = merged_photo;
}


//-------------------------------------------------------------
// Filter 10 - Detect Image Edges - Salma
//-------------------------------------------------------------
void ImageEdges(Image& image)
{
    grayscale(image);

    int threshold = 30;
    Image original = image;

    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            int current_pixel =
                original.getPixel(x, y, 0);

            int right_pixel = current_pixel;
            int down_pixel = current_pixel;

            if (x + 1 < image.width)
                right_pixel =
                original.getPixel(x + 1, y, 0);

            if (y + 1 < image.height)
                down_pixel =
                original.getPixel(x, y + 1, 0);

            int pixel_subtraction =
                abs(current_pixel - right_pixel);

            int pixel_subtraction2 =
                abs(current_pixel - down_pixel);

            if (pixel_subtraction > threshold ||
                pixel_subtraction2 > threshold)
            {
                image.setPixel(x, y, 0, 0);
                image.setPixel(x, y, 1, 0);
                image.setPixel(x, y, 2, 0);
            }
            else
            {
                image.setPixel(x, y, 0, 255);
                image.setPixel(x, y, 1, 255);
                image.setPixel(x, y, 2, 255);
            }
        }
    }
}


//-------------------------------------------------------------
// Filter 11 - Crop Image - Youssef
//-------------------------------------------------------------
void CropImage(Image& image)
{
    int x, y, w, h;

    cout << "Enter start X: ";
    cin >> x;

    cout << "Enter start Y: ";
    cin >> y;

    cout << "Enter width: ";
    cin >> w;

    cout << "Enter height: ";
    cin >> h;

    if (x < 0 || y < 0 ||
        w <= 0 || h <= 0 ||
        x + w > image.width ||
        y + h > image.height)
    {
        cout << "Invalid crop dimensions." << endl;
        return;
    }

    Image NEW_image(w, h);

    for (int i = 0; i < w; i++)
    {
        for (int j = 0; j < h; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                NEW_image(i, j, k) =
                    image(x + i, y + j, k);
            }
        }
    }

    image = NEW_image;
}


//-------------------------------------------------------------
// Filter 12 - Blur Image - Malak
//-------------------------------------------------------------
void Blur(Image& image)
{
    int radius = 15;

    Image new_image = image;

    for (int x = radius;
        x < image.width - radius;
        x++)
    {
        for (int y = radius;
            y < image.height - radius;
            y++)
        {
            int r = 0;
            int g = 0;
            int b = 0;

            for (int i = -radius; i <= radius; i++)
            {
                for (int j = -radius; j <= radius; j++)
                {
                    r += image.getPixel(x + i, y + j, 0);
                    g += image.getPixel(x + i, y + j, 1);
                    b += image.getPixel(x + i, y + j, 2);
                }
            }

            int numberOfPixels =
                (2 * radius + 1) *
                (2 * radius + 1);

            new_image.setPixel(
                x, y, 0, r / numberOfPixels);

            new_image.setPixel(
                x, y, 1, g / numberOfPixels);

            new_image.setPixel(
                x, y, 2, b / numberOfPixels);
        }
    }

    image = new_image;
}


//-------------------------------------------------------------
// Filter 13 - Fix Sunlight - Jana
//-------------------------------------------------------------
void fixsunlight(Image& image)
{
    float percentage;

    cout << "Enter blue reduction percentage (0 to 100): ";
    cin >> percentage;

    if (percentage < 0 || percentage > 100)
    {
        cout << "Invalid percentage." << endl;
        return;
    }

    float factor =
        1 - percentage / 100.0f;

    Image new_photo(image.width, image.height);

    for (int w = 0; w < image.width; w++)
    {
        for (int h = 0; h < image.height; h++)
        {
            new_photo(w, h, 0) =
                image(w, h, 0);

            new_photo(w, h, 1) =
                image(w, h, 1);

            new_photo(w, h, 2) =
                (int)(image(w, h, 2) * factor);
        }
    }

    image = new_photo;
}


//-------------------------------------------------------------
// Filter 14 - Old TV - Salma
//-------------------------------------------------------------
void Old_TV(Image& image)
{
    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (y % 2 == 0)
                {
                    int Pixel =
                        image.getPixel(x, y, k);

                    int newPixel =
                        Pixel - (Pixel * 0.4);

                    image.setPixel(
                        x, y, k, newPixel);
                }
            }
        }
    }
}


//-------------------------------------------------------------
// Filter 15 - Purple / Wano Night - Youssef
//-------------------------------------------------------------
void Purple(Image& image)
{
    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            int red =
                image.getPixel(x, y, 0);

            int green =
                image.getPixel(x, y, 1);

            int blue =
                image.getPixel(x, y, 2);

            red = red * 1.2;
            green = green * 0.5;
            blue = blue * 1.2;

            if (red > 255)
                red = 255;

            if (green > 255)
                green = 255;

            if (blue > 255)
                blue = 255;

            image.setPixel(x, y, 0, red);
            image.setPixel(x, y, 1, green);
            image.setPixel(x, y, 2, blue);
        }
    }
}


//-------------------------------------------------------------
// Filter 16 - Infrared - Malak
//-------------------------------------------------------------
void Infrared(Image& image)
{
    Image new_image = image;

    for (int H = 0; H < image.height; H++)
    {
        for (int W = 0; W < image.width; W++)
        {
            new_image(W, H, 0) = 255;

            new_image(W, H, 1) =
                255 - image(W, H, 1);

            new_image(W, H, 2) =
                255 - image(W, H, 2);
        }
    }

    image = new_image;
}


//-------------------------------------------------------------
// Filter 17 - Skew - Jana - Salma
//-------------------------------------------------------------
void skew(Image& image)
{
    int width = image.width;
    int height = image.height;

    double angle;

    cout << "Enter skew angle: ";
    cin >> angle;

    double shear =
        tan(angle * 3.141592653589793 / 180.0);

    int newWidth =
        width + abs((int)(shear * height));

    if (newWidth <= 0)
    {
        cout << "Invalid angle." << endl;
        return;
    }

    Image result(newWidth, height);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int newX =
                x + (int)(shear * (height - y));

            if (newX >= 0 && newX < newWidth)
            {
                for (int c = 0; c < 3; c++)
                {
                    result(newX, y, c) =
                        image(x, y, c);
                }
            }
        }
    }

    image = result;
}


//-------------------------------------------------------------
// Filter 18 - Oil Painting - Jana - Salma
//-------------------------------------------------------------
void oilPainting(Image& image)
{
    cout << "Choose brush size:" << endl;
    cout << "1. Small brush" << endl;
    cout << "2. Large brush" << endl;

    int choice;
    cin >> choice;

    int radius;

    if (choice == 1)
    {
        radius = 1;
    }
    else if (choice == 2)
    {
        radius = 3;
    }
    else
    {
        cout << "Invalid choice." << endl;
        return;
    }

    Image result(image.width, image.height);

    for (int x = 0; x < image.width; x++)
    {
        for (int y = 0; y < image.height; y++)
        {
            int count[10] = {};
            int sumRed[10] = {};
            int sumGreen[10] = {};
            int sumBlue[10] = {};

            for (int nx = x - radius;
                nx <= x + radius;
                nx++)
            {
                for (int ny = y - radius;
                    ny <= y + radius;
                    ny++)
                {
                    if (nx < 0 ||
                        nx >= image.width ||
                        ny < 0 ||
                        ny >= image.height)
                    {
                        continue;
                    }

                    int red =
                        image(nx, ny, 0);

                    int green =
                        image(nx, ny, 1);

                    int blue =
                        image(nx, ny, 2);

                    int brightness =
                        (red + green + blue) / 3;

                    int group =
                        brightness * 10 / 256;

                    count[group]++;
                    sumRed[group] += red;
                    sumGreen[group] += green;
                    sumBlue[group] += blue;
                }
            }

            int largestGroup = 0;

            for (int g = 1; g < 10; g++)
            {
                if (count[g] >
                    count[largestGroup])
                {
                    largestGroup = g;
                }
            }

            result(x, y, 0) =
                sumRed[largestGroup] /
                count[largestGroup];

            result(x, y, 1) =
                sumGreen[largestGroup] /
                count[largestGroup];

            result(x, y, 2) =
                sumBlue[largestGroup] /
                count[largestGroup];
        }
    }

    image = result;
}


//-------------------------------------------------------------
// Menu - Salma
//-------------------------------------------------------------
int Menu()
{
    int options;

    cout << endl;
    cout << "========================================" << endl;
    cout << "             BABY PHOTOSHOP             " << endl;
    cout << "========================================" << endl;

    cout << "1- Filter 1: Grayscale Conversion" << endl;
    cout << "2- Filter 2: Black and White" << endl;
    cout << "3- Filter 3: Invert Image" << endl;
    cout << "4- Filter 4: Adding a Frame" << endl;
    cout << "5- Filter 5: Flip Image" << endl;
    cout << "6- Filter 6: Rotate Image" << endl;
    cout << "7- Filter 7: Darken and Lighten Image" << endl;
    cout << "8- Filter 8: Resize Image" << endl;
    cout << "9- Filter 9: Merge Images" << endl;
    cout << "10- Filter 10: Detect Image Edges" << endl;
    cout << "11- Filter 11: Crop Image" << endl;
    cout << "12- Filter 12: Blur Image" << endl;
    cout << "13- Filter 13: Fix Sunlight" << endl;
    cout << "14- Filter 14: Old TV" << endl;
    cout << "15- Filter 15: Purple / Wano Night" << endl;
    cout << "16- Filter 16: Infrared" << endl;
    cout << "17- Filter 17: Skew" << endl;
    cout << "18- Filter 18: Oil Painting" << endl;
    cout << "19- Save" << endl;
    cout << "20- Exit" << endl;

    cout << "========================================" << endl;
    cout << "Enter Your Option: ";
    cin >> options;

    return options;
}


//-------------------------------------------------------------
// Save - Salma
//-------------------------------------------------------------
void Save()
{
    string user_input;
    string new_name;

    cout << "Do you want to change image name? (yes/no): ";
    cin >> user_input;

    if (user_input == "yes" ||
        user_input == "Yes")
    {
        cout << "Enter new name: ";
        cin >> new_name;

        current_image_filename = new_name;
    }

    current_image.saveImage(current_image_filename);

    cout << "Saving as: "
        << current_image_filename << endl;

    cout << "Image saved successfully." << endl;
}


//-------------------------------------------------------------
// Exit - Salma
//-------------------------------------------------------------
void Exit()
{
    string user;

    cout << "Do you want to save before exit? (Yes/No): ";
    cin >> user;

    if (user == "Yes" ||
        user == "yes")
    {
        Save();
    }

    cout << "Goodbye!" << endl;
}


//-------------------------------------------------------------
// Main - Salma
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
            ResizeMenu(current_image);
            break;

        case 9:
        {
            string second_filename;

            cout << "Enter second image name: ";
            cin >> second_filename;

            fstream file(second_filename);

            if (file)
            {
                file.close();

                Image second_image;
                second_image.loadNewImage(second_filename);

                Merge(current_image, second_image);
            }
            else
            {
                cout << "File doesn't exist." << endl;
            }

            break;
        }

        case 10:
            ImageEdges(current_image);
            break;

        case 11:
            CropImage(current_image);
            break;

        case 12:
            Blur(current_image);
            break;

        case 13:
            fixsunlight(current_image);
            break;

        case 14:
            Old_TV(current_image);
            break;

        case 15:
            Purple(current_image);
            break;

        case 16:
            Infrared(current_image);
            break;

        case 17:
            skew(current_image);
            break;

        case 18:
            oilPainting(current_image);
            break;

        case 19:
            Save();
            break;

        case 20:
            Exit();
            exit = true;
            break;

        default:
            cout << "Invalid option." << endl;
        }

    } while (exit == false);

    return 0;
}