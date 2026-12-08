#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class MyCircularDeque {
  public:
    MyCircularDeque(int k) : capacity(k) {
      container.reserve(k);
    }

    bool insertFront(int value) {
      if (isFull()) {
        return false;
      }
      ++size;
      front = (front + capacity - 1) % capacity;
      container[front] = value;
      return true;
    }

    bool insertLast(int value) {
      if (isFull()) {
        return false;
      }
      ++size;

      container[back] = value;
      back = (back + 1) % capacity;
      return true;
    }

    bool deleteFront() {
      if (isEmpty()) {
        return false;
      }
      front = (front + 1) % capacity;
      --size;
      return true;
    }

    bool deleteLast() {
      if (isEmpty()) {
        return false;
      }

      back = (back + capacity - 1) % capacity;
      --size;
      return true;
    }

    int getFront() {
      if (isEmpty()) {
        return -1;
      }
      return container[front];
    }

    int getRear() {
      if (isEmpty()) {
        return -1;
      }
      return container[(back + capacity - 1) % capacity];
    }

    bool isEmpty() {
      return size == 0;
    }

    bool isFull() {
      return size == capacity;
    }

  private:
    //[front, back)
    std::vector<int> container;
    int front = 0;
    int back = 0;
    int size = 0;
    int capacity = 0;
};

/**
 * Your MyCircularDeque object will be instantiated and called as such:
 * MyCircularDeque* obj = new MyCircularDeque(k);
 * bool param_1 = obj->insertFront(value);
 * bool param_2 = obj->insertLast(value);
 * bool param_3 = obj->deleteFront();
 * bool param_4 = obj->deleteLast();
 * int param_5 = obj->getFront();
 * int param_6 = obj->getRear();
 * bool param_7 = obj->isEmpty();
 * bool param_8 = obj->isFull();
 */
//leetcode submit region end(Prohibit modification and deletion)

TEST(design_circular_deque, demo) {
  {
    MyCircularDeque solution(3);
    ASSERT_TRUE(solution.insertLast(1));
    ASSERT_TRUE(solution.insertLast(2));
    ASSERT_TRUE(solution.insertFront(3));
    ASSERT_FALSE(solution.insertFront(4));
    ASSERT_EQ(solution.getRear(), 2);
    ASSERT_TRUE(solution.isFull());
    ASSERT_TRUE(solution.deleteLast());
    ASSERT_TRUE(solution.insertFront(4));
    ASSERT_EQ(solution.getFront(), 4);
    ASSERT_FALSE(solution.isEmpty());
    ASSERT_TRUE(solution.deleteFront());
    ASSERT_EQ(solution.getFront(), 3);
  }
}
