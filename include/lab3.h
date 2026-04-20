#pragma once
#include <opencv2/opencv.hpp>
#include <map>
#include <vector>
#include <iostream>

class Marker {
	private:
		cv::Mat image;
		cv::Mat hsvImage;

		struct Info {
			std::string color;
			cv::Rect bounds;
			cv::Point center;
			double area;
		};
		std::map<std::string, std::pair<cv::Scalar, cv::Scalar>> colorRanges;
	public:
		Marker();
		void load_image(const std::string& path);
		cv::Mat create_color_mask(const std::string& colorName);
		std::vector<Info> find_marker(const cv::Mat& mask, const std::string& colorName);
		std::vector<Info> find_all_markers();
		void draw_results(const std::vector<Info>& markers);
};
