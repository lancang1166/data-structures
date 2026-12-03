//chatGPT写的测试代码

#include "MeldableHeap.h"

#include <vector>
#include <iostream>
#include <set>
#include <random>
#include <cassert>
#include <string>

// 检查堆的基本状态是否与参考容器一致
void checkState(
    const MeldableHeap<int>& heap,
    const std::multiset<int>& ref
) {
    // 检查元素数量
    assert(heap.getSize() == static_cast<int>(ref.size()));

    // 检查是否为空
    assert(heap.isEmpty() == ref.empty());

    // 检查最小值
    if (!ref.empty()) {
        assert(heap.findMin() == *ref.begin());
    }
}

// 不断删除堆中的最小值，并与 multiset 对照
void drainAndCheck(
    MeldableHeap<int>& heap,
    std::multiset<int>& ref
) {
    while (!heap.isEmpty()) {
        assert(!ref.empty());

        int expected = *ref.begin();
        int actual = heap.remove();

        // 检查删除结果
        assert(actual == expected);

        ref.erase(ref.begin());

        // 检查删除后的堆状态
        checkState(heap, ref);
    }

    assert(ref.empty());
    assert(heap.getSize() == 0);
    assert(heap.isEmpty());
}

// 批量插入测试
void testBatch(
    const std::string& testName,
    const std::vector<int>& values
) {
    MeldableHeap<int> heap;
    std::multiset<int> ref;

    for (int x : values) {
        heap.add(x);
        ref.insert(x);

        checkState(heap, ref);
    }

    std::cout << "\n========== " << testName << " ==========\n";

    heap.print();

    drainAndCheck(heap, ref);

    std::cout << "[PASS] " << testName << '\n';
}

// 测试单元素
void testSingleElement() {
    MeldableHeap<int> heap;
    std::multiset<int> ref;

    assert(heap.isEmpty());
    assert(heap.getSize() == 0);

    heap.add(42);
    ref.insert(42);

    checkState(heap, ref);

    heap.print();

    assert(heap.remove() == 42);
    ref.erase(ref.begin());

    checkState(heap, ref);

    assert(heap.isEmpty());

    heap.print();

    std::cout << "[PASS] Single Element\n";
}

// 测试复制构造、复制赋值和自我赋值
void testCopyOperations() {
    MeldableHeap<int> original;
    std::multiset<int> originalRef;

    std::vector<int> values = {
        9, 4, 7, 4, 1, 20, -3
    };

    for (int x : values) {
        original.add(x);
        originalRef.insert(x);
    }

    // ---------- 复制构造 ----------
    MeldableHeap<int> copied(original);
    std::multiset<int> copiedRef = originalRef;

    checkState(copied, copiedRef);

    // 修改副本，检查是否影响原对象
    copied.add(-100);
    copiedRef.insert(-100);

    checkState(copied, copiedRef);
    checkState(original, originalRef);

    // ---------- 复制赋值 ----------
    MeldableHeap<int> assigned;
    std::multiset<int> assignedRef;

    assigned.add(999);
    assigned.add(888);

    assigned = original;
    assignedRef = originalRef;

    checkState(assigned, assignedRef);

    // ---------- 自我赋值 ----------
    assigned = assigned;

    checkState(assigned, assignedRef);

    // 修改赋值后的对象，不应该影响原对象
    assigned.add(-200);
    assignedRef.insert(-200);

    checkState(assigned, assignedRef);
    checkState(original, originalRef);

    // 分别排空，验证元素集合
    drainAndCheck(copied, copiedRef);
    drainAndCheck(assigned, assignedRef);
    drainAndCheck(original, originalRef);

    std::cout << "[PASS] Copy Operations\n";
}

// 随机混合操作测试
void testRandomMixed() {
    MeldableHeap<int> heap;
    std::multiset<int> ref;

    std::mt19937 gen(12345);

    std::uniform_int_distribution<int> valueDist(-1000, 1000);
    std::uniform_int_distribution<int> operationDist(0, 99);

    const int operationCount = 20000;

    for (int i = 0; i < operationCount; i++) {

        // 堆为空时必须插入
        // 否则约 60% 概率插入，40% 概率删除
        if (ref.empty() || operationDist(gen) < 60) {

            int x = valueDist(gen);

            heap.add(x);
            ref.insert(x);
        }
        else {
            int expected = *ref.begin();
            int actual = heap.remove();

            assert(actual == expected);

            ref.erase(ref.begin());
        }

        // 每次操作后都进行检查
        checkState(heap, ref);
    }

    // 输出最终结构，随机测试结束时通常还有不少节点，
    // 因此这里不打印整棵树，避免输出过长。
    drainAndCheck(heap, ref);

    std::cout << "[PASS] Random Mixed Test: "
        << operationCount << " operations\n";
}

int main() {

    // 1. 单元素测试
    testSingleElement();

    // 2. 升序插入
    testBatch(
        "Ascending Insertion",
        { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }
    );

    // 3. 降序插入
    testBatch(
        "Descending Insertion",
        { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 }
    );

    // 4. 重复值和负数
    testBatch(
        "Duplicates and Negatives",
        { -10, -3, 5, -3, 0, 8, 8, 5, 2, 0 }
    );

    // 5. 复制操作
    testCopyOperations();

    // 6. 随机混合操作
    testRandomMixed();

    std::cout << "\n================================\n";
    std::cout << "       ALL TESTS PASSED!\n";
    std::cout << "================================\n";

    return 0;
}
