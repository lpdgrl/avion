#include "AvionEngineCore/core/Common/EventQueue.hpp"
namespace avion::core::common
{

  void EventQueue::Push(EventChangedFiles event) noexcept
  {
    std::scoped_lock scope_lock(m_mutex);
    m_queue.push_back(event);
    m_is_empty = false;
  }

  std::optional<std::vector<EventQueue::EventChangedFiles>> EventQueue::Consume() noexcept
  {
    std::optional<std::vector<EventChangedFiles>> result;
    std::vector<EventChangedFiles> events;

    std::scoped_lock scope_lock(m_mutex);
    std::size_t num_el_queue = m_queue.size();
    events.reserve(num_el_queue);

    if (m_queue.empty())
    {
      return result;
    }

    while (!m_queue.empty())
    {
      events.emplace_back(m_queue.front());
      m_queue.pop_front();
    }

    result = std::move(events);
    m_is_empty = true;
    return result;
  }

  bool EventQueue::IsEmpty() const noexcept
  {
    return m_is_empty;
  }

} // namespace avion::common
