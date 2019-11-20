#pragma once
#include <array>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <opencv2/opencv.hpp>
#include <queue>

#include <thread>

namespace xread {

	class ImageBuffer {

	private:
		std::mutex x_mutex{};
		std::atomic<unsigned> front_side = 0;

		bool m_read_ready = false;
		bool m_valid = true;

		typedef std::queue<cv::Mat> Buffer;
		Buffer buffer;

		std::condition_variable cv;
		std::condition_variable write_condition;
	
		std::unique_ptr<std::thread> m_thread;
		
	public:

		std::shared_ptr<std::thread> setProvider(std::function<cv::Mat(void)>);
		
		cv::Mat pop_front();
		void push(const cv::Mat &a);
	};

}