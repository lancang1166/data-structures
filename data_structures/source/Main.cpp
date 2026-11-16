//chatGPT写的测试代码


#include "BinaryHeap.h"

#include <iostream>
#include <set>
#include <vector>
#include <random>
#include <string>
#include <cstdlib>

using Heap = BinaryHeap<int>;


// ============================================================
// 测试失败处理
// ============================================================

[[noreturn]] void fail(
    Heap& heap,
    const std::string& message
) {
    std::cerr << "\n========== TEST FAILED ==========\n";
    std::cerr << message << '\n';

    heap.print();

    std::exit(EXIT_FAILURE);
}


// ============================================================
// 检查 size 是否正确
// ============================================================

void checkSize(
    Heap& heap,
    const std::multiset<int>& reference,
    const std::string& context
) {
    if (heap.getSize() != static_cast<int>(reference.size())) {
        fail(heap, context + ": size 不一致");
    }

    if (heap.isEmpty() != reference.empty()) {
        fail(heap, context + ": isEmpty() 不一致");
    }
}


// ============================================================
// 将堆中所有元素依次删除，并与 multiset 对照
// ============================================================

void drainAndCompare(
    Heap& heap,
    std::multiset<int>& reference,
    const std::string& name
) {
    while (!reference.empty()) {

        int expected = *reference.begin();
        int actual = heap.remove();

        if (actual != expected) {
            fail(
                heap,
                name +
                ": remove() 返回错误，actual=" +
                std::to_string(actual) +
                ", expected=" +
                std::to_string(expected)
            );
        }

        reference.erase(reference.begin());

        checkSize(
            heap,
            reference,
            name + " after remove"
        );
    }

    if (!heap.isEmpty()) {
        fail(heap, name + ": 删除完成后堆仍然非空");
    }
}


// ============================================================
// 确定性测试
// ============================================================

void runDeterministicTest(
    const std::string& name,
    const std::vector<int>& values,
    int initialCapacity = 1,
    bool showTree = true
) {
    std::cout << "\n===== Scenario: "
        << name
        << " =====\n";

    Heap heap(initialCapacity);
    std::multiset<int> reference;

    // 插入
    for (int x : values) {

        if (!heap.add(x)) {
            fail(heap, "add() 返回 false");
        }

        reference.insert(x);

        checkSize(
            heap,
            reference,
            name + " after add"
        );
    }

    // 打印当前树
    if (showTree) {
        heap.print();
    }

    // 全部删除并对照
    drainAndCompare(heap, reference, name);

    std::cout << "[PASS] " << name << '\n';
}


// ============================================================
// 随机混合操作测试
// ============================================================

void runRandomTest() {

    std::cout << "\n===== Random Mixed Test =====\n";

    Heap heap(1);
    std::multiset<int> reference;

    std::mt19937 generator(20261116);

    std::uniform_int_distribution<int> valueDist(-500, 500);
    std::bernoulli_distribution addDist(0.6);

    const int operationCount = 20000;

    for (int step = 1; step <= operationCount; ++step) {

        int x = valueDist(generator);

        // 空堆必须插入，非空堆按概率选择操作
        bool doAdd = reference.empty() || addDist(generator);

        if (doAdd) {

            if (!heap.add(x)) {
                fail(
                    heap,
                    "随机插入失败，step=" +
                    std::to_string(step)
                );
            }

            reference.insert(x);
        }
        else {

            int expected = *reference.begin();
            int actual = heap.remove();

            if (actual != expected) {
                fail(
                    heap,
                    "随机删除错误，step=" +
                    std::to_string(step) +
                    ", actual=" +
                    std::to_string(actual) +
                    ", expected=" +
                    std::to_string(expected)
                );
            }

            reference.erase(reference.begin());
        }

        checkSize(
            heap,
            reference,
            "random step " + std::to_string(step)
        );
    }

    // 最后清空堆
    drainAndCompare(heap, reference, "Random Final Drain");

    std::cout << "[PASS] Random Mixed Test: "
        << operationCount
        << " operations\n";
}


// ============================================================
// Main
// ============================================================

int main() {

    // 1. 单元素
    runDeterministicTest(
        "Single Element",
        { 7 }
    );

    // 2. 递增插入
    runDeterministicTest(
        "Ascending Insertion",
        { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }
    );

    // 3. 递减插入
    runDeterministicTest(
        "Descending Insertion",
        { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 }
    );

    // 4. 重复值与负数
    runDeterministicTest(
        "Duplicates and Negatives",
        { 5, -3, 5, 0, -3, 8, 8, -10, 2, 0 }
    );

    // 5. 特别关注 trickleDown 中只有左孩子的情况
    runDeterministicTest(
        "Single Left Child",
        { 1, 2, 3, 4, 5 }
    );

    // 6. 扩容和缩容压力测试
    std::vector<int> largeSequence;

    for (int i = 1000; i >= 0; --i) {
        largeSequence.push_back(i);
    }

    runDeterministicTest(
        "Resize Stress",
        largeSequence,
        1,
        false
    );

    // 7. 随机混合插入与删除
    runRandomTest();

    std::cout << "\n================================\n";
    std::cout << "ALL TESTS PASSED!\n";
    std::cout << "================================\n";

    return 0;
}
