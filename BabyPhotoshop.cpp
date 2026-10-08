#include <iostream>
#include <fstream>
#include "image_class.h"

using namespace std;
//load function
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
    // merge
    void Resize(Image& image, int new_w, int new_h) {
        Image new_photo(new_w, new_h);

        float w_ratio = (float)image.width / new_w;
        float h_ratio = (float)image.height / new_h;

        for (int H = 0; H < new_h; H++) {
            for (int W = 0; W < new_w; W++) {
                int old_H = (int)(H * h_ratio);
                int old_W = (int)(W * w_ratio);

                for (int c = 0; c < 3; c++) {
                    new_photo(W, H, c) = image(old_W, old_H, c);
                }
            }
        }

        image = new_photo;
    }


    void Merge(Image& image1, Image& image2) {
        int choice;
        int width, height;

        cout << "1. Resize both images first then merge\n";
        cout << "2. Merge the common area\n";
        cin >> choice;

        if (choice == 1) {
            if (image1.width > image2.width)
                width = image1.width;
            else
                width = image2.width;

            if (image1.height > image2.height)
                height = image1.height;
            else
                height = image2.height;

            Resize(image1, width, height);
            Resize(image2, width, height);
        }
        else if (choice == 2) {
            if (image1.width < image2.width)
                width = image1.width;
            else
                width = image2.width;

            if (image1.height < image2.height)
                height = image1.height;
            else
                height = image2.height;
        }
        else {
            cout << "Invalid choice\n";
            return;
        }

        Image merged_photo(width, height);

        for (int H = 0; H < height; H++) {
            for (int W = 0; W < width; W++) {
                for (int c = 0; c < 3; c++) {
                    merged_photo(W, H, c) =
                        (image1(W, H, c) + image2(W, H, c)) / 2;
                }
            }
        }

        image1 = merged_photo;
    }
    //fix sunlight
    void fixsunlight(Image& image) {
        float precentage;
        cout << "Enter blue reduction precentage (0 to 100)\n";
        cin >> precentage;
        if (precentage < 0 || precentage > 100) {
            cout << "Invalid precentage\n";
            return;

        }
        float factor = 1 - precentage / 100.0f;
        Image new_photo(image.width, image.height);
        for (int w = 0; w < image.width; w++) {
            for (int h = 0; h < image.height; h++) {
                new_photo(w, h, 0) = image(w, h, 0);
                new_photo(w, h, 1) = image(w, h, 1);
                new_photo(w, h, 2) = (int)(image(w, h, 2) * factor);
            }

        }
        image = new_photo;
    }
    //oil painting
    void oilPainting(Image& image) {
        cout << "Choose brush size:\n";
        cout << "1. Small brush\n";
        cout << "2. Large brush\n";

        int choice;
        cin >> choice;

        int radius;

        if (choice == 1)
            radius = 1;
        else if (choice == 2)
            radius = 3;
        else {
            cout << "Invalid choice\n";
            return;
        }

        Image result(image.width, image.height);

        for (int x = 0; x < image.width; x++) {
            for (int y = 0; y < image.height; y++) {

                int count[10] = {};
                int sumRed[10] = {};
                int sumGreen[10] = {};
                int sumBlue[10] = {};

                for (int nx = x - radius; nx <= x + radius; nx++) {
                    for (int ny = y - radius; ny <= y + radius; ny++) {

                        if (nx < 0 || nx >= image.width ||
                            ny < 0 || ny >= image.height) {
                            continue;
                        }

                        int red = image(nx, ny, 0);
                        int green = image(nx, ny, 1);
                        int blue = image(nx, ny, 2);

                        int brightness = (red + green + blue) / 3;
                        int group = brightness * 10 / 256;

                        count[group]++;
                        sumRed[group] += red;
                        sumGreen[group] += green;
                        sumBlue[group] += blue;
                    }
                }

                int largestGroup = 0;

                for (int g = 1; g < 10; g++) {
                    if (count[g] > count[largestGroup]) {
                        largestGroup = g;
                    }
                }

                result(x, y, 0) =
                    sumRed[largestGroup] / count[largestGroup];

                result(x, y, 1) =
                    sumGreen[largestGroup] / count[largestGroup];

                result(x, y, 2) =
                    sumBlue[largestGroup] / count[largestGroup];
            }
        }

        image = result;
    }
    //skew filter
    void skew(Image& image)
    {
        int width = image.width;
        int height = image.height;

        double angle;
        cout << "Enter skew angle: ";
        cin >> angle;

        double shear = tan(angle * 3.141592653589793 / 180.0);

        int newWidth = width + abs((int)(shear * height));

        Image result(newWidth, height);

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                int newX = x + (int)(shear * (height - y));

                if (newX >= 0 && newX < newWidth)
                {
                    for (int c = 0; c < 3; c++)
                    {
                        result(newX, y, c) = image(x, y, c);
                    }
                }
            }
        }

        image = result;
    }