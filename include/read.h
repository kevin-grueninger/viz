#pragma once 
#include < thread>
#include <mutex>
#include <vector>
#include <atomic>

#include <opencv2/opencv.hpp>
namespace xread {

  typedef cv::Mat Buffer;

class DBuf {

  std::atomic<size_t> m_read_counter = 0;

  std::vector<Buffer> m_read_buffer;
  std::vector<Buffer> m_write_buffer;

  std::mutex m_read_lock, m_write_lock, m_switchlock;
  std::condition_variable m_read_condition;
  std::condition_variable m_write_condition;

  bool m_valid = true;

  std::unique_ptr<std::thread> m_thread;

  

public:
  std::shared_ptr<std::thread> setProvider(std::function<cv::Mat(void)>);

  Buffer get();
  void push(const cv::Mat &a);
};
} // namespace xread