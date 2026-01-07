#ifndef _DEQUE_H
#define _DEQUE_H

#include <iostream>
using namespace std;

template <class T>
class Deque
{
public:
    // 修正：C++11 前 const 成员需在初始化列表初始化
    Deque() : ARR_SIZE(16)
    {
        rootCapacity = 32; // 初始根数组容量（给扩容留空间）
        rootArr = new T *[rootCapacity];
        // 根数组初始中间位置（避免初期就扩容）
        rootFrontIndex = rootBackIndex = rootCapacity >> 1;
        // 初始化第一个分段数组
        rootArr[rootFrontIndex] = new T[ARR_SIZE];
        // 空队列标记
        indexOfFront = -1;
        indexOfBack = -1;
    }

    ~Deque()
    {
        // 释放所有分段数组
        for (int i = rootBackIndex; i <= rootFrontIndex; i++)
        {
            if (rootArr[i] != nullptr)
            {
                delete[] rootArr[i];
                rootArr[i] = nullptr;
            }
        }
        // 释放根数组
        delete[] rootArr;
        rootArr = nullptr;
    }

    // pushFront：往右侧加（前=右）
    void pushFront(T *s)
    {
        if (s == nullptr) return;

        // 1. 空队列：插入到分段数组中间（初始位置）
        if (rootBackIndex == rootFrontIndex && indexOfFront < 0)
        {
            indexOfFront = ARR_SIZE >> 1; // 中间位置（8）
            indexOfBack = indexOfFront;   // 前后指针重合
            rootArr[rootFrontIndex][indexOfFront] = *s;
        }
        // 2. 当前分段数组右侧还有空间（往大索引走）
        else if (indexOfFront < ARR_SIZE - 1)
        {
            ++indexOfFront; // 右侧加（索引+1）
            rootArr[rootFrontIndex][indexOfFront] = *s;
        }
        // 3. 当前分段数组右侧满了：新增右侧分段数组
        else
        {
            addFrontArr();       // 根数组右侧新增分段数组
            indexOfFront = 0;    // 新分段数组的最左侧（后续往右侧加）
            rootArr[rootFrontIndex][indexOfFront] = *s;
        }
    }

    // pushBack：往左侧加（后=左）
    void pushBack(T *s)
    {
        if (s == nullptr) return;

        // 1. 空队列：插入到分段数组中间
        if (rootBackIndex == rootFrontIndex && indexOfBack < 0)
        {
            indexOfBack = ARR_SIZE >> 1; // 中间位置（8）
            indexOfFront = indexOfBack;  // 前后指针重合
            rootArr[rootBackIndex][indexOfBack] = *s;
        }
        // 2. 当前分段数组左侧还有空间（往小索引走）
        else if (indexOfBack > 0)
        {
            --indexOfBack; // 左侧加（索引-1）
            rootArr[rootBackIndex][indexOfBack] = *s;
        }
        // 3. 当前分段数组左侧满了：新增左侧分段数组
        else
        {
            addBackArr();        // 根数组左侧新增分段数组
            indexOfBack = ARR_SIZE - 1; // 新分段数组的最右侧（后续往左侧加）
            rootArr[rootBackIndex][indexOfBack] = *s;
        }
    }

    // popFront：从右侧取（前=右）
    T* popFront()
    {
        // 空队列
        if (rootFrontIndex == rootBackIndex && indexOfFront < 0)
            return nullptr;

        // 拷贝元素（避免返回栈地址导致野指针）
        T* result = new T(rootArr[rootFrontIndex][indexOfFront]);

        // 1. 最后一个元素：清空队列
        if (rootFrontIndex == rootBackIndex && indexOfFront == indexOfBack)
        {
            indexOfFront = indexOfBack = -1;
        }
        // 2. 当前分段数组还有元素：往左侧挪（索引-1）
        else if (indexOfFront > 0)
        {
            --indexOfFront;
        }
        // 3. 当前分段数组空了：删除右侧分段数组
        else
        {
            removeFrontArr();
            indexOfFront = ARR_SIZE - 1; // 回到前一个分段数组的最右侧
        }

        return result;
    }

    // popBack：从左侧取（后=左）
    T* popBack()
    {
        // 空队列
        if (rootFrontIndex == rootBackIndex && indexOfBack < 0)
            return nullptr;

        // 拷贝元素（避免野指针）
        T* result = new T(rootArr[rootBackIndex][indexOfBack]);

        // 1. 最后一个元素：清空队列
        if (rootFrontIndex == rootBackIndex && indexOfFront == indexOfBack)
        {
            indexOfFront = indexOfBack = -1;
        }
        // 2. 当前分段数组还有元素：往右侧挪（索引+1）
        else if (indexOfBack < ARR_SIZE - 1)
        {
            ++indexOfBack;
        }
        // 3. 当前分段数组空了：删除左侧分段数组
        else
        {
            removeBackArr();
            indexOfBack = 0; // 回到后一个分段数组的最左侧
        }

        return result;
    }

    // showInfo：val=true 显示男性（sex=true），val=false 显示女性（sex=false）
    void showInfo(bool val)
    {
        if (rootFrontIndex == rootBackIndex && indexOfFront < 0)
        {
            cout << "Deque is empty!" << endl;
            return;
        }

        if (val)
        {
            // 显示男性：从队头（右）到队尾（左）遍历
            int curRoot = rootFrontIndex;
            int curIdx = indexOfFront;

            // 遍历当前队头分段数组（从右到左）
            for (; curIdx >= 0; --curIdx)
            {
                if (rootArr[curRoot][curIdx].sex)
                    cout << rootArr[curRoot][curIdx] << endl;
            }

            // 遍历根数组中剩余的分段数组（从右到左）
            for (curRoot = rootFrontIndex - 1; curRoot >= rootBackIndex; --curRoot)
            {
                for (curIdx = ARR_SIZE - 1; curIdx >= 0; --curIdx)
                {
                    if (rootArr[curRoot][curIdx].sex)
                        cout << rootArr[curRoot][curIdx] << endl;
                }
            }
        }
        else
        {
            // 显示女性：从队尾（左）到队头（右）遍历
            int curRoot = rootBackIndex;
            int curIdx = indexOfBack;

            // 遍历当前队尾分段数组（从左到右）
            for (; curIdx < ARR_SIZE; ++curIdx)
            {
                if (!rootArr[curRoot][curIdx].sex)
                    cout << rootArr[curRoot][curIdx] << endl;
            }

            // 遍历根数组中剩余的分段数组（从左到右）
            for (curRoot = rootBackIndex + 1; curRoot <= rootFrontIndex; ++curRoot)
            {
                for (curIdx = 0; curIdx < ARR_SIZE; ++curIdx)
                {
                    if (!rootArr[curRoot][curIdx].sex)
                        cout << rootArr[curRoot][curIdx] << endl;
                }
            }
        }
    }

private:
    T** rootArr;          // 根数组（存储分段数组指针）
    int rootCapacity;     // 根数组总容量
    int rootFrontIndex;   // 队头分段数组在根数组的索引（右侧）
    int rootBackIndex;    // 队尾分段数组在根数组的索引（左侧）
    int indexOfFront;     // 队头元素在当前分段数组的索引（右侧）
    int indexOfBack;      // 队尾元素在当前分段数组的索引（左侧）
    const int ARR_SIZE;   // 每个分段数组的大小（固定16）

    // 扩容根数组（根数组满时调用）
    void expandArr()
    {
        int newCapacity = rootCapacity * 2;
        T** newRootArr = new T*[newCapacity];
        // 初始化新根数组为nullptr
        for (int i = 0; i < newCapacity; ++i)
            newRootArr[i] = nullptr;

        // 计算新的根数组起始位置（居中，避免再次快速扩容）
        int oldSegCount = rootFrontIndex - rootBackIndex + 1;
        int newBackIdx = (newCapacity - oldSegCount) / 2;

        // 拷贝旧分段数组指针到新根数组
        for (int i = 0; i < oldSegCount; ++i)
            newRootArr[newBackIdx + i] = rootArr[rootBackIndex + i];

        // 更新根数组指针和容量
        delete[] rootArr;
        rootArr = newRootArr;
        rootCapacity = newCapacity;
        rootBackIndex = newBackIdx;
        rootFrontIndex = newBackIdx + oldSegCount - 1;
    }

    // 新增队头分段数组（根数组右侧）
    void addFrontArr()
    {
        // 根数组右侧满了，先扩容
        if (rootFrontIndex == rootCapacity - 1)
            expandArr();
        // 根数组索引右移，新增分段数组
        rootFrontIndex++;
        rootArr[rootFrontIndex] = new T[ARR_SIZE];
    }

    // 新增队尾分段数组（根数组左侧）
    void addBackArr()
    {
        // 根数组左侧满了，先扩容
        if (rootBackIndex == 0)
            expandArr();
        // 根数组索引左移，新增分段数组
        rootBackIndex--;
        rootArr[rootBackIndex] = new T[ARR_SIZE];
    }

    // 删除队头分段数组（当前分段数组空时）
    void removeFrontArr()
    {
        // 保留最后一个分段数组（避免根数组空）
        if (rootFrontIndex == rootBackIndex)
            return;
        // 释放分段数组，根数组索引左移
        delete[] rootArr[rootFrontIndex];
        rootArr[rootFrontIndex] = nullptr;
        rootFrontIndex--;
    }

    // 删除队尾分段数组（当前分段数组空时）
    void removeBackArr()
    {
        // 保留最后一个分段数组
        if (rootFrontIndex == rootBackIndex)
            return;
        // 释放分段数组，根数组索引右移
        delete[] rootArr[rootBackIndex];
        rootArr[rootBackIndex] = nullptr;
        rootBackIndex++;
    }
};

#endif