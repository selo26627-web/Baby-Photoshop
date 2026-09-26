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







