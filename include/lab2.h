#pragma once
#include <chrono>
#include <opencv2/opencv.hpp>
#include <random>
#include <glm/glm.hpp>
class Lab2 {
	private:
		void show_image(const cv::Mat& image, const std::string& windowName);
		void draw_primitives(const cv::Mat& image);
		void draw_frame(float t);
		float elapsed();
		cv::Mat canvas;
		std::random_device rd;
		std::unique_ptr<std::mt19937> gen;
		std::unique_ptr<std::uniform_real_distribution<float>> dist;
		float speed = 2.0f;
		glm::vec2 currentPos;
		std::chrono::time_point<std::chrono::steady_clock> startTime;
		float lastDirChange = 0.0f;
		glm::vec2 dir;
		float deltaTime;
	public:
		void init();
		void start();
};
