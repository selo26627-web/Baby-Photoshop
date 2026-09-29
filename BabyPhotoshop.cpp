#define _CRT_SECURE_NO_WARNINGS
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
}