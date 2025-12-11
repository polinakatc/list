#include "../gtest/gtest.h"
#include "TList_arr.h"  

TEST(TListArrayTest, DefaultConstructor)
{
    TListArray<int> list;
    EXPECT_TRUE(list.IsEmpty());
    EXPECT_EQ(list.GetSize(), 0);
    EXPECT_GE(list.GetCapacity(), 10);
}

TEST(TListArrayTest, ConstructorWithSize)
{
    TListArray<int> list(20);
    EXPECT_TRUE(list.IsEmpty());
    EXPECT_EQ(list.GetSize(), 0);
    EXPECT_GE(list.GetCapacity(), 20);
}

TEST(TListArrayTest, ConstructorWithVector)
{
    std::vector<int> vec = {1, 2, 3, 4, 5};
    TListArray<int> list(vec);
    EXPECT_FALSE(list.IsEmpty());
    EXPECT_EQ(list.GetSize(), 5);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[4], 5);
}

TEST(TListArrayTest, CopyConstructor)
{
    TListArray<int> list1;
    list1.PushBack(10);
    list1.PushBack(20);
    list1.PushBack(30);
    
    TListArray<int> list2(list1);
    EXPECT_EQ(list2.GetSize(), 3);
    EXPECT_EQ(list2[0], 10);
    EXPECT_EQ(list2[1], 20);
    EXPECT_EQ(list2[2], 30);
}

TEST(TListArrayTest, MoveConstructor)
{
    TListArray<int> list1;
    list1.PushBack(5);
    list1.PushBack(15);
    
    TListArray<int> list2(std::move(list1));
    EXPECT_EQ(list2.GetSize(), 2);
    EXPECT_TRUE(list1.IsEmpty());
}

TEST(TListArrayTest, AssignmentOperator)
{
    TListArray<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    list1.PushBack(3);
    
    TListArray<int> list2;
    list2 = list1;
    EXPECT_EQ(list2.GetSize(), 3);
    EXPECT_EQ(list2[0], 1);
    EXPECT_EQ(list2[1], 2);
    EXPECT_EQ(list2[2], 3);
}

TEST(TListArrayTest, MoveAssignmentOperator)
{
    TListArray<int> list1;
    list1.PushBack(7);
    list1.PushBack(14);
    
    TListArray<int> list2;
    list2 = std::move(list1);
    EXPECT_EQ(list2.GetSize(), 2);
    EXPECT_TRUE(list1.IsEmpty());
}

TEST(TListArrayTest, EqualityOperator)
{
    TListArray<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    
    TListArray<int> list2;
    list2.PushBack(1);
    list2.PushBack(2);
    
    EXPECT_TRUE(list1 == list2);
}

TEST(TListArrayTest, InequalityOperator)
{
    TListArray<int> list1;
    list1.PushBack(1);
    
    TListArray<int> list2;
    list2.PushBack(2);
    
    EXPECT_TRUE(list1 != list2);
}

TEST(TListArrayTest, IndexOperator)
{
    TListArray<int> list;
    list.PushBack(100);
    list.PushBack(200);
    list.PushBack(300);
    
    EXPECT_EQ(list[0], 100);
    EXPECT_EQ(list[1], 200);
    EXPECT_EQ(list[2], 300);
    
    list[1] = 250;
    EXPECT_EQ(list[1], 250);
    
    EXPECT_THROW(list[5], std::out_of_range);
}

TEST(TListArrayTest, ConstIndexOperator)
{
    TListArray<int> list;
    list.PushBack(42);
    list.PushBack(84);
    
    const TListArray<int>& constList = list;
    EXPECT_EQ(constList[0], 42);
    EXPECT_EQ(constList[1], 84);
    
    EXPECT_THROW(constList[3], std::out_of_range);
}

TEST(TListArrayTest, ConcatenationOperator)
{
    TListArray<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    
    TListArray<int> list2;
    list2.PushBack(3);
    list2.PushBack(4);
    
    TListArray<int> result = list1 + list2;
    EXPECT_EQ(result.GetSize(), 4);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
    EXPECT_EQ(result[3], 4);
}

TEST(TListArrayTest, PushFront)
{
    TListArray<int> list;
    list.PushFront(3);
    list.PushFront(2);
    list.PushFront(1);
    
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 3);
}

TEST(TListArrayTest, PushBack)
{
    TListArray<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 3);
}

TEST(TListArrayTest, PopFront)
{
    TListArray<int> list;
    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);
    
    int val1 = list.PopFront();
    EXPECT_EQ(val1, 10);
    EXPECT_EQ(list.GetSize(), 2);
    EXPECT_EQ(list[0], 20);
    
    int val2 = list.PopFront();
    EXPECT_EQ(val2, 20);
    EXPECT_EQ(list.GetSize(), 1);
    
    int val3 = list.PopFront();
    EXPECT_EQ(val3, 30);
    EXPECT_TRUE(list.IsEmpty());
    
    EXPECT_THROW(list.PopFront(), std::runtime_error);
}

TEST(TListArrayTest, PopBack)
{
    TListArray<int> list;
    list.PushBack(5);
    list.PushBack(10);
    list.PushBack(15);
    
    int val1 = list.PopBack();
    EXPECT_EQ(val1, 15);
    EXPECT_EQ(list.GetSize(), 2);
    EXPECT_EQ(list[1], 10);
    
    int val2 = list.PopBack();
    EXPECT_EQ(val2, 10);
    EXPECT_EQ(list.GetSize(), 1);
    
    int val3 = list.PopBack();
    EXPECT_EQ(val3, 5);
    EXPECT_TRUE(list.IsEmpty());
    
    EXPECT_THROW(list.PopBack(), std::runtime_error);
}

TEST(TListArrayTest, EraseNode)
{
    TListArray<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    list.PushBack(4);
    
    list.EraseNode(1);
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 3);
    EXPECT_EQ(list[2], 4);
    
    list.EraseNode(0);
    EXPECT_EQ(list.GetSize(), 2);
    EXPECT_EQ(list[0], 3);
    
    EXPECT_THROW(list.EraseNode(5), std::out_of_range);
}

TEST(TListArrayTest, IsEmpty)
{
    TListArray<int> list;
    EXPECT_TRUE(list.IsEmpty());
    
    list.PushBack(1);
    EXPECT_FALSE(list.IsEmpty());
    
    list.PopFront();
    EXPECT_TRUE(list.IsEmpty());
}

TEST(TListArrayTest, IsFull)
{
    TListArray<int> list(3);
    EXPECT_FALSE(list.IsFull());
    
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    EXPECT_TRUE(list.IsFull());
}

TEST(TListArrayTest, Count)
{
    TListArray<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(1);
    list.PushBack(3);
    list.PushBack(1);
    
    EXPECT_EQ(list.Count(1), 3);
    EXPECT_EQ(list.Count(2), 1);
    EXPECT_EQ(list.Count(5), 0);
}

TEST(TListArrayTest, FindAll)
{
    TListArray<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(1);
    list.PushBack(3);
    list.PushBack(1);
    
    int positions[10];
    int found = 0;
    
    list.FindAll(1, positions, 10, found);
    EXPECT_EQ(found, 3);
    EXPECT_EQ(positions[0], 0);
    EXPECT_EQ(positions[1], 2);
    EXPECT_EQ(positions[2], 4);
    
    int smallPositions[2];
    list.FindAll(1, smallPositions, 2, found);
    EXPECT_EQ(found, 2);
    EXPECT_EQ(smallPositions[0], 0);
    EXPECT_EQ(smallPositions[1], 2);
}

TEST(TListArrayTest, BeginEnd)
{
    TListArray<int> list;
    EXPECT_EQ(list.begin(), -1);
    EXPECT_EQ(list.end(), -1);
    
    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);
    
    EXPECT_NE(list.begin(), -1);
    EXPECT_EQ(list.end(), -1);
}

TEST(TListArrayTest, FileOperations)
{
    TListArray<int> list;
    list.PushBack(100);
    list.PushBack(200);
    list.PushBack(300);
    
    list.SaveToFile("test_array.bin");
    
    TListArray<int> loadedList;
    loadedList.LoadFromFile("test_array.bin");
    
    EXPECT_EQ(loadedList.GetSize(), 3);
    EXPECT_EQ(loadedList[0], 100);
    EXPECT_EQ(loadedList[1], 200);
    EXPECT_EQ(loadedList[2], 300);
    
    remove("test_array.bin");
}

TEST(TListArrayTest, StreamOutput)
{
    TListArray<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    std::stringstream ss;
    ss << list;
    
    EXPECT_EQ(ss.str(), "1 -> 2 -> 3");
}

TEST(TListArrayTest, StreamInput)
{
    TListArray<int> list;
    std::stringstream ss("10 20 30 40");
    ss >> list;
    
    EXPECT_EQ(list.GetSize(), 4);
    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);
    EXPECT_EQ(list[3], 40);
}

TEST(TListArrayTest, AutoResize)
{
    TListArray<int> list(3);
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    EXPECT_TRUE(list.IsFull());
    EXPECT_EQ(list.GetCapacity(), 3);
    
    list.PushBack(4);
    EXPECT_FALSE(list.IsFull());
    EXPECT_GT(list.GetCapacity(), 3);
    EXPECT_EQ(list.GetSize(), 4);
    EXPECT_EQ(list[3], 4);
}
