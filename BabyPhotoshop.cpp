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
void flip() {
    void horizontalFlip(Image & image)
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

    void verticalFlip(Image & image)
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
}