#pragma once
#include <array>
#include <atomic>
#include <condition_variable>
#include <queue>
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

  typedef std::queue<cv::Mat> Buffer;
  Buffer buffer;

  size_t backbuffer = 100;
  std::condition_variable cv;

public:
  ImageBuffer();

public:
  //std::shared_ptr<std::thread> setProvider(std::function<cv::Mat(void)>);

  cv::Mat& pop();
  void push(const cv::Mat& a);
  size_t getSize();
  size_t buffer_size(){return backbuffer;}

  cv::Mat& peek();
  bool read_ready();

  void operator <<(const cv::Mat& a) {push(a);}
  cv::Mat& operator >> (cv::Mat& other) { return other = pop();}
};

} // namespace xread
