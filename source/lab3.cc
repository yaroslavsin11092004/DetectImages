#include "lab3.h"
#include <opencv2/highgui.hpp>
#include <opencv2/opencv.hpp>
Marker::Marker() {
  colorRanges = {
    {"red1", {cv::Scalar(0, 100, 100), cv::Scalar(10, 255,255)}},
    {"red2", {cv::Scalar(100, 100, 100), cv::Scalar(179, 255,255)}},
    {"blue", {cv::Scalar(100,100,100), cv::Scalar(130, 255,255)}},
    {"green", {cv::Scalar(40, 100, 100), cv::Scalar(80, 255,255)}},
    {"yellow", {cv::Scalar(20,100,100), cv::Scalar(35,255,255)}},
    {"purple", {cv::Scalar(130,50,50), cv::Scalar(160, 255,255)}},
    {"pink", {cv::Scalar(140, 50,50), cv::Scalar(170, 255,255)}}
  };
}
void Marker::load_image(const std::string& path) {
  image = cv::imread(path);
  if (image.empty())
    throw std::runtime_error("Failed to load image!");
  cv::cvtColor(image, hsvImage, cv::COLOR_BGR2HSV);
}
cv::Mat Marker::create_color_mask(const std::string& colorName) {
  cv::Mat mask;
  if (colorName == "red") {
    cv::Mat mask1, mask2;
    cv::inRange(hsvImage, colorRanges["red1"].first, colorRanges["red1"].second, mask1);
    cv::inRange(hsvImage, colorRanges["red2"].first, colorRanges["red2"].second, mask2);
    cv::bitwise_or(mask1, mask2, mask);
  } else if (colorRanges.find(colorName) != colorRanges.end()) {
    cv::inRange(hsvImage, colorRanges[colorName].first, colorRanges[colorName].second, mask);
  } else {
    throw std::runtime_error("Unknown color!");
  }
  cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5,5));
  cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
  cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
  return mask;
}
std::vector<Marker::Info> Marker::find_marker(const cv::Mat& mask, const std::string& colorName) {
  std::vector<Info> markers;
  std::vector<std::vector<cv::Point>> contours;
  std::vector<cv::Vec4i> hierarchy;
  cv::findContours(mask, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
  for (const auto& contour : contours) {
    double area = cv::contourArea(contour);
    if (area > 300) {
      cv::Rect bbox = cv::boundingRect(contour);
      cv::Point center(bbox.x + bbox.width / 2.0f, bbox.y + bbox.height / 2.0f);
      double aspectRatio = static_cast<double>(bbox.width) / bbox.height;
      if (aspectRatio > 0.3 && aspectRatio < 3.0) {
        Info info{};
        info.area = area;
        info.center = center;
        info.bounds = bbox;
        info.color = colorName;
        markers.emplace_back(info);
      }
    }
  }
  return markers;
}
std::vector<Marker::Info> Marker::find_all_markers() {
  std::vector<Info> allMarkers;
  std::vector<std::string> colorToFind = {
    "red", "green", "yellow", "purple", "pink", "blue"
  };
  for (const auto& color : colorToFind) {
    cv::Mat mask = create_color_mask(color);
    std::vector<Info> markers = find_marker(mask, color);
    allMarkers.insert(allMarkers.end(), markers.begin(), markers.end());
  }
  return allMarkers;
}
void Marker::draw_results(const std::vector<Marker::Info>& markers) {
  cv::Mat result = image.clone();
  for (const auto& marker : markers) {
    cv::rectangle(result, marker.bounds, cv::Scalar(0,255,0), 2);
    cv::circle(result, marker.center, 5, cv::Scalar(0,0,255), -1);
    int baseline;
    cv::Size textSize = cv::getTextSize(marker.color, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseline);
    cv::Point textOrg(marker.bounds.x, marker.bounds.y - 5);
    cv::rectangle(result, cv::Point(textOrg.x, textOrg.y - textSize.height),
        cv::Point(textOrg.x + textSize.width, textOrg.y + baseline),
        cv::Scalar(0,0,0), -1);
    cv::putText(result, marker.color, textOrg, 
                       cv::FONT_HERSHEY_SIMPLEX, 0.5, 
                       cv::Scalar(255, 255, 255), 1);
  }
  cv::imshow("Markers", result);
  cv::waitKey(0);
}
