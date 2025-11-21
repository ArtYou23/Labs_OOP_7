#include <gtest/gtest.h>
#include "fixed_buffer.h"
#include "queue.h"

class FixedBufferTest : public ::testing::Test {
protected:
    void SetUp() override {
        buffer = std::make_unique<fixed_buffer>(1024);
    }

    void TearDown() override {
        buffer.reset();
    }

    std::unique_ptr<fixed_buffer> buffer;
};

TEST_F(FixedBufferTest, BasicAllocation) {
    void* ptr1 = buffer->allocate(64, 1);
    void* ptr2 = buffer->allocate(128, 1);
    
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    EXPECT_NE(ptr1, ptr2);
}

TEST_F(FixedBufferTest, MemoryReuse) {
    void* ptr1 = buffer->allocate(64, 1);
    buffer->deallocate(ptr1, 64, 1);
    
    void* ptr2 = buffer->allocate(64, 1);
    EXPECT_EQ(ptr1, ptr2); 
}

TEST_F(FixedBufferTest, Overflow) {
    void* ptr1 = buffer->allocate(1000, 1);
    EXPECT_NE(ptr1, nullptr);
    
    EXPECT_THROW(buffer->allocate(100, 1), std::bad_alloc);
}

class QueueIntTest : public ::testing::Test {
protected:
    void SetUp() override {
        buffer = std::make_unique<fixed_buffer>(1024);
        queue = std::make_unique<Queue<int>>(buffer.get());
    }

    std::unique_ptr<fixed_buffer> buffer;
    std::unique_ptr<Queue<int>> queue;
};

TEST_F(QueueIntTest, BasicOperations) {
    EXPECT_TRUE(queue->empty());
    EXPECT_EQ(queue->size(), 0);
    
    queue->push(10);
    queue->push(20);
    
    EXPECT_FALSE(queue->empty());
    EXPECT_EQ(queue->size(), 2);
    EXPECT_EQ(queue->front(), 10);
    
    queue->pop();
    EXPECT_EQ(queue->front(), 20);
    EXPECT_EQ(queue->size(), 1);
    
    queue->pop();
    EXPECT_TRUE(queue->empty());
}

TEST_F(QueueIntTest, FIFOBehavior) {
    queue->push(1);
    queue->push(2);
    queue->push(3);
    
    EXPECT_EQ(queue->front(), 1);
    queue->pop();
    EXPECT_EQ(queue->front(), 2);
    queue->pop();
    EXPECT_EQ(queue->front(), 3);
}

TEST_F(QueueIntTest, IteratorTest) {
    queue->push(1);
    queue->push(2);
    queue->push(3);
    
    std::vector<int> result;
    for (auto it = queue->begin(); it != queue->end(); ++it) {
        result.push_back(*it);
    }
    
    EXPECT_EQ(result, std::vector<int>({1, 2, 3}));
}

TEST_F(QueueIntTest, RangeBasedFor) {
    queue->push(10);
    queue->push(20);
    queue->push(30);
    
    std::vector<int> result;
    for (const auto& item : *queue) {
        result.push_back(item);
    }
    
    EXPECT_EQ(result, std::vector<int>({10, 20, 30}));
}

struct TestStruct {
    int id;
    std::string name;
    
    bool operator==(const TestStruct& other) const {
        return id == other.id && name == other.name;
    }
};

class QueueStructTest : public ::testing::Test {
protected:
    void SetUp() override {
        buffer = std::make_unique<fixed_buffer>(2048);
        queue = std::make_unique<Queue<TestStruct>>(buffer.get());
    }

    std::unique_ptr<fixed_buffer> buffer;
    std::unique_ptr<Queue<TestStruct>> queue;
};

TEST_F(QueueStructTest, ComplexType) {
    TestStruct s1{1, "Alice"};
    TestStruct s2{2, "Bob"};
    
    queue->push(s1);
    queue->push(s2);
    
    EXPECT_EQ(queue->front(), s1);
    queue->pop();
    EXPECT_EQ(queue->front(), s2);
}

TEST_F(QueueStructTest, MoveSemantics) {
    queue->push(TestStruct{1, "Test"});
    
    Queue<TestStruct> moved_queue = std::move(*queue);
    EXPECT_FALSE(moved_queue.empty());
    EXPECT_TRUE(queue->empty());
    
    EXPECT_EQ(moved_queue.front().id, 1);
    EXPECT_EQ(moved_queue.front().name, "Test");
}

TEST_F(QueueStructTest, Clear) {
    queue->push(TestStruct{1, "A"});
    queue->push(TestStruct{2, "B"});
    
    EXPECT_EQ(queue->size(), 2);
    queue->clear();
    EXPECT_TRUE(queue->empty());
    EXPECT_EQ(queue->size(), 0);
}

TEST(IntegrationTest, MemoryReuseIntegration) {
    fixed_buffer buffer(256);
    Queue<int> queue(&buffer);
    
    queue.push(100);
    queue.push(200);
    void* original_ptr = &queue.front();
    
    queue.pop();
    queue.pop();
    
    queue.push(300);
    void* new_ptr = &queue.front();
    
    EXPECT_EQ(original_ptr, new_ptr);
}

TEST(QueueExceptionTest, FrontOnEmptyQueue) {
    fixed_buffer buffer(1024);
    Queue<int> queue(&buffer);
    
    EXPECT_THROW(queue.front(), std::runtime_error);
    EXPECT_THROW(std::as_const(queue).front(), std::runtime_error);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}