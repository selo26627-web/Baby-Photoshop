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
