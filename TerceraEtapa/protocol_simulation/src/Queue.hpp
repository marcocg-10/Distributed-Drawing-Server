#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <mutex>
#include <queue>
#include <condition_variable>

/**
 * @brief A thread-safe generic queue for consumer-producer pattern.
 */
template <typename DataType>
class Queue {
 private:
  std::mutex mutex;
  std::condition_variable canProduce;
  std::condition_variable canConsume;
  std::queue<DataType> queue;
  size_t capacity;

 public:
  /// Constructor
  explicit Queue(size_t capacity) : capacity(capacity) {}

  /// Destructor
  ~Queue() = default;

  /// Produces an element that is pushed in the queue
  void enqueue(const DataType& data) {
    std::unique_lock<std::mutex> lock(mutex);
    canProduce.wait(lock, [this] { return queue.size() < capacity; });
    queue.push(data);
    canConsume.notify_one();
  }

  /// Consumes the next available element
  DataType dequeue() {
    std::unique_lock<std::mutex> lock(mutex);
    canConsume.wait(lock, [this] { return !queue.empty(); });
    DataType result = queue.front();
    queue.pop();
    canProduce.notify_one();
    return result;
  }
};

#endif  // QUEUE_HPP