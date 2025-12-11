#include "../gtest/gtest.h"
#include "TList.h"  

// Тесты для конструкторов
TEST(TListTest, DefaultConstructor)
{
    TList<int> list;
    EXPECT_TRUE(list.IsEmpty());
    EXPECT_EQ(list.GetSize(), 0);
}

TEST(TListTest, VectorConstructor)
{
    std::vector<int> vec = {1, 2, 3, 4};
    TList<int> list(vec);
    EXPECT_FALSE(list.IsEmpty());
    EXPECT_EQ(list.GetSize(), 4);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[3], 4);
}

TEST(TListTest, CopyConstructor)
{
    TList<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    list1.PushBack(3);
    
    TList<int> list2(list1);
    EXPECT_EQ(list2.GetSize(), 3);
    EXPECT_EQ(list2[0], 1);
    EXPECT_EQ(list2[1], 2);
    EXPECT_EQ(list2[2], 3);
}

TEST(TListTest, MoveConstructor)
{
    TList<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    
    TList<int> list2(std::move(list1));
    EXPECT_EQ(list2.GetSize(), 2);
    EXPECT_TRUE(list1.IsEmpty());
}

// Тесты для операторов
TEST(TListTest, AssignmentOperator)
{
    TList<int> list1;
    list1.PushBack(10);
    list1.PushBack(20);
    
    TList<int> list2;
    list2 = list1;
    EXPECT_EQ(list2.GetSize(), 2);
    EXPECT_EQ(list2[0], 10);
    EXPECT_EQ(list2[1], 20);
}

TEST(TListTest, MoveAssignmentOperator)
{
    TList<int> list1;
    list1.PushBack(5);
    list1.PushBack(15);
    
    TList<int> list2;
    list2 = std::move(list1);
    EXPECT_EQ(list2.GetSize(), 2);
    EXPECT_TRUE(list1.IsEmpty());
}

TEST(TListTest, EqualityOperator)
{
    TList<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    
    TList<int> list2;
    list2.PushBack(1);
    list2.PushBack(2);
    
    EXPECT_TRUE(list1 == list2);
}

TEST(TListTest, InequalityOperator)
{
    TList<int> list1;
    list1.PushBack(1);
    
    TList<int> list2;
    list2.PushBack(2);
    
    EXPECT_TRUE(list1 != list2);
}

TEST(TListTest, IndexOperator)
{
    TList<int> list;
    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);
    
    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);
    
    // Проверка на исключение при выходе за границы
    EXPECT_THROW(list[5], std::out_of_range);
}

TEST(TListTest, ConcatenationOperator)
{
    TList<int> list1;
    list1.PushBack(1);
    list1.PushBack(2);
    
    TList<int> list2;
    list2.PushBack(3);
    list2.PushBack(4);
    
    TList<int> result = list1 + list2;
    EXPECT_EQ(result.GetSize(), 4);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[3], 4);
}

// Тесты для основных методов
TEST(TListTest, PushFront)
{
    TList<int> list;
    list.PushFront(3);
    list.PushFront(2);
    list.PushFront(1);
    
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[2], 3);
}

TEST(TListTest, PushBack)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[2], 3);
}

TEST(TListTest, PopFront)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    
    int value = list.PopFront();
    EXPECT_EQ(value, 1);
    EXPECT_EQ(list.GetSize(), 1);
    EXPECT_EQ(list[0], 2);
    
    // Попытка взять из пустого списка
    list.PopFront();
    EXPECT_THROW(list.PopFront(), std::runtime_error);
}

TEST(TListTest, PopBack)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    int value = list.PopBack();
    EXPECT_EQ(value, 3);
    EXPECT_EQ(list.GetSize(), 2);
    EXPECT_EQ(list[1], 2);
}

TEST(TListTest, AddNode)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(3);
    
    list.AddNode(0, 2);  // Добавить после позиции 0
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 2);
    EXPECT_EQ(list[2], 3);
    
    // Проверка на неверную позицию
    EXPECT_THROW(list.AddNode(5, 10), std::out_of_range);
}

TEST(TListTest, EraseNode)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    list.EraseNode(1);  // Удалить элемент на позиции 1
    EXPECT_EQ(list.GetSize(), 2);
    EXPECT_EQ(list[0], 1);
    EXPECT_EQ(list[1], 3);
}

TEST(TListTest, IsEmpty)
{
    TList<int> list;
    EXPECT_TRUE(list.IsEmpty());
    
    list.PushBack(1);
    EXPECT_FALSE(list.IsEmpty());
}

TEST(TListTest, IsFull)
{
    TList<int> list;
    // Для списка всегда false
    EXPECT_FALSE(list.IsFull());
}

// Тесты для дополнительных методов
TEST(TListTest, Count)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(1);
    list.PushBack(3);
    list.PushBack(1);
    
    EXPECT_EQ(list.Count(1), 3);
    EXPECT_EQ(list.Count(2), 1);
    EXPECT_EQ(list.Count(5), 0);  // Нет такого элемента
}

TEST(TListTest, FindAll)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(1);
    list.PushBack(3);
    list.PushBack(1);
    
    size_t positions[10];
    size_t count = list.FindAll(1, positions, 10);
    
    EXPECT_EQ(count, 3);
    EXPECT_EQ(positions[0], 0);
    EXPECT_EQ(positions[1], 2);
    EXPECT_EQ(positions[2], 4);
    
    // Тест с ограниченным массивом
    size_t smallPositions[2];
    count = list.FindAll(1, smallPositions, 2);
    EXPECT_EQ(count, 3);  // Всего нашлось 3, но записали только 2
    EXPECT_EQ(smallPositions[0], 0);
    EXPECT_EQ(smallPositions[1], 2);
}

TEST(TListTest, FileOperations)
{
    TList<int> list;
    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);
    
    // Сохраняем в файл
    list.SaveToFile("test.bin");
    
    // Загружаем из файла
    TList<int> loadedList;
    loadedList.LoadFromFile("test.bin");
    
    EXPECT_EQ(loadedList.GetSize(), 3);
    EXPECT_EQ(loadedList[0], 10);
    EXPECT_EQ(loadedList[1], 20);
    EXPECT_EQ(loadedList[2], 30);
    
    // Очищаем тестовый файл
    remove("test.bin");
}

// Тест на потоковый вывод
TEST(TListTest, StreamOutput)
{
    TList<int> list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);
    
    std::stringstream ss;
    ss << list;
    
    EXPECT_EQ(ss.str(), "1 <-> 2 <-> 3");
}

// Тест на потоковый ввод
TEST(TListTest, StreamInput)
{
    TList<int> list;
    std::stringstream ss("10 20 30 40");
    ss >> list;
    
    EXPECT_EQ(list.GetSize(), 4);
    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[3], 40);
}
