#include "read.h"

#include <mutex>
#include <thread>
#include <vector>

#include <opencv2/opencv.hpp>
namespace xread {

Buffer DBuf::get() {

  if (m_read_counter >= m_read_buffer.size()) {	
    m_read_counter = 0;
    m_read_buffer.clear();

	m_write_lock.lock();
	std::swap(m_read_buffer, m_write_buffer);
  }
   return m_read_buffer[m_read_counter++];
}

} // namespace xread