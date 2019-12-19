#pragma once
#include <array>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <opencv2/opencv.hpp>

#include <thread>

namespace xread {

class ImageBuffer {

private:
  std::mutex x_mutex{};
  std::mutex read_mutex{};
  std::mutex write_mutex{};

  std::atomic<unsigned> cnt = 0;
  size_t m_backbuffer;

  typedef std::deque<cv::Mat> Buffer;
  Buffer buffer;

  std::condition_variable cv;

public:
  ImageBuffer(size_t backbuffer = 100);

public:
  //std::shared_ptr<std::thread> setProvider(std::function<cv::Mat(void)>);

  cv::Mat pop_front();
  void push(const cv::Mat& a);
  unsigned getSize();
};

} // namespace xread
