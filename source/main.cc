#include "lab2.h"
#include "lab3.h"
int main() {
	Marker marker;
	marker.load_image("/home/yaroslavsinyakov/source/c++/VisualImages/build/image_png.png");
	auto markers = marker.find_all_markers();
	marker.draw_results(markers);
	return 0;
}
