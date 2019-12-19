#include "xread.h"

#include <algorithm>
#include <iostream>

#include <chrono>

namespace xread
{

ImageBuffer::ImageBuffer(size_t backbuffer) : m_backbuffer(backbuffer){

}

cv::Mat ImageBuffer::pop_front()
{
  //std::cout << "reading..." << std::endl;
  if (cnt == 0)
  {
    std::unique_lock<std::mutex> rc(read_mutex);
    cv.wait(rc);
  }
  std::unique_lock<std::mutex> rg(x_mutex);
  cv::Mat ret = buffer.front();
  buffer.pop_front();
  --cnt;
  cv.notify_one();
  //std::cout << "finished reading: " << cnt << std::endl;
  return ret;
}

void ImageBuffer::push(const cv::Mat &a)
{
  //std::cout << "writing..." << std::endl;

  if (cnt > m_backbuffer) {
    std::unique_lock<std::mutex> wc(write_mutex);
    cv.wait(wc, [&] { return cnt < 10; });
  }

  std::unique_lock<std::mutex> wg(x_mutex);
  buffer.emplace_back(a);
  cv.notify_one();
  ++cnt;

  //std::cout << "finished writing: " << cnt << std::endl;
}
unsigned ImageBuffer::getSize() { return buffer.size(); }

} // namespace xread
