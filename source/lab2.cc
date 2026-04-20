#include "lab2.h"
#include <chrono>
#include <opencv2/core.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/opencv.hpp>
#include <glm/glm.hpp>
#include <random>
void Lab2::show_image(const cv::Mat& image, const std::string& windowName) {
	while (true) {
    draw_frame(elapsed());
    cv::imshow(windowName, image);
  	int key = cv::waitKey(10);
    if (key == 27) break;
    	if (cv::getWindowProperty(windowName, cv::WND_PROP_VISIBLE) < 1) {
      	break;
      }
    }
  cv::destroyWindow(windowName);
}
void Lab2::draw_primitives(const cv::Mat& image) {
  cv::line(image, cv::Point(10,10), cv::Point(110, 10), cv::Scalar(255, 0, 0), 3);
  cv::rectangle(image, cv::Point(10, 20), cv::Point(100,200), cv::Scalar(0, 255, 0), 2);
  cv::circle(image, cv::Point(100, 350), 50, cv::Scalar(255,255,0), -1);
  cv::ellipse(image, cv::Point(100, 450), cv::Size(100, 70), 30, 0,360, cv::Scalar(255, 0, 255), 2);
  cv::putText(canvas, "Sinyakov Y.S. Group 22-PM", cv::Point(500, 500), cv::FONT_HERSHEY_COMPLEX, 0.5, cv::Scalar(255,255,0),2);
  std::vector<cv::Point> pts = {
    cv::Point(400, 10),
    cv::Point(380, 10),
    cv::Point(450, 100),
    cv::Point(420, 120),
    cv::Point(350, 90)
  };
  cv::polylines(image, pts,true, cv::Scalar(255,255,0), 2);
}
void Lab2::start() {
  canvas = cv::Mat(600, 800, CV_8UC3, cv::Scalar(0,0,0));
  //draw_primitives(canvas);
  show_image(canvas, "window");
}
void Lab2::init() {
  startTime = std::chrono::steady_clock::now();
  gen = std::make_unique<std::mt19937>(rd());
  dist = std::make_unique<std::uniform_real_distribution<float>>(0.0f, 100.0f);
  currentPos = glm::vec2(0.0f, 0.0f);
  deltaTime = 0.016f;
}
void Lab2::draw_frame(float t) {
  if (std::abs(lastDirChange - t) > 0.5f) {
    lastDirChange = t;
    dir = glm::vec2(dist->operator()(*gen), dist->operator()(*gen));
    dir = glm::normalize(dir);
  }
  glm::vec2 framePos = currentPos + dir * speed * t;
   if (framePos.x + 300 > 600) {
        framePos.x = 600 - 300;
        dir.x *= -1;
        framePos = currentPos + dir * speed * t;
    }
    if (framePos.x < 0) {
        framePos.x = 0;
        dir.x *= -1;
        framePos = currentPos + dir * speed * t;
    }
    
    if (framePos.y + 50 > 800) {
        framePos.y = 800 - 50;
        dir.y *= -1;
        framePos = currentPos + dir * speed * t;
    }
    if (framePos.y < 0) {
        framePos.y = 0;
        dir.y *= -1;
        framePos = currentPos + dir * speed * t;
    }
  canvas.setTo(cv::Scalar(0,0,0));
  cv::putText(canvas, "Sinyakov Y.S. Group 22-PM", cv::Point(framePos.x, framePos.y), cv::FONT_HERSHEY_COMPLEX, 0.5, cv::Scalar(255,255,0),2);
  currentPos = framePos;
}
float Lab2::elapsed() {
  auto currentTime = std::chrono::steady_clock::now();
  return std::chrono::duration<float>(currentTime - startTime).count();
}
