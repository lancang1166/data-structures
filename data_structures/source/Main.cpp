//chatGPT写的测试代码

#include "Sorting.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <limits>
#include <cstdlib>

// 排序函数指针
using SortFunction = void(*)(Array<int>&);

struct Sorter {
    std::string name;
    SortFunction sort;
};

struct TestCase {
    std::string name;
    std::vector<int> data;
};

// 输出数组，方便定位错误
void printVector(const std::vector<int>& values) {
    const int displayLimit = 30;

    std::cout << "[";

    for (int i = 0; i < static_cast<int>(values.size())
        && i < displayLimit; i++) {
        std::cout << values[i];

        if (i + 1 < static_cast<int>(values.size())
            && i + 1 < displayLimit) {
            std::cout << ", ";
        }
    }

    if (static_cast<int>(values.size()) > displayLimit) {
        std::cout << ", ...";
    }

    std::cout << "]\n";
}

// 执行一次测试
void runOneCase(
    const Sorter& sorter,
    const TestCase& test,
    bool showPass = true
) {
    // 将 vector 数据复制到自己的 Array
    Array<int> actual(static_cast<int>(test.data.size()));

    for (int i = 0; i < actual.getLength(); i++) {
        actual[i] = test.data[i];
    }

    // 生成参考答案
    std::vector<int> expected = test.data;
    std::sort(expected.begin(), expected.end());

    // 执行自己的排序算法
    sorter.sort(actual);

    // 检查结果
    bool passed = true;

    if (actual.getLength() != static_cast<int>(expected.size())) {
        passed = false;
    }
    else {
        for (int i = 0; i < actual.getLength(); i++) {
            if (actual[i] != expected[i]) {
                passed = false;
                break;
            }
        }
    }

    // 输出结果
    if (!passed) {
        std::cerr << "\n[FAIL] "
            << sorter.name << " / "
            << test.name << "\n";

        std::cerr << "Expected: ";
        printVector(expected);

        std::cerr << "Actual:   ";

        std::vector<int> actualVector;
        for (int i = 0; i < actual.getLength(); i++) {
            actualVector.push_back(actual[i]);
        }

        printVector(actualVector);

        std::exit(EXIT_FAILURE);
    }

    if (showPass) {
        std::cout << "[PASS] " << test.name << '\n';
    }
}

// 生成基本测试数据
std::vector<TestCase> createBasicTests() {
    std::vector<TestCase> tests;

    tests.push_back({
        "Empty",
        {}
        });

    tests.push_back({
        "Single Element",
        { 42 }
        });

    tests.push_back({
        "Two Elements",
        { 2, 1 }
        });

    tests.push_back({
        "Ascending",
        { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }
        });

    tests.push_back({
        "Descending",
        { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 }
        });

    tests.push_back({
        "All Equal",
        { 5, 5, 5, 5, 5, 5, 5, 5 }
        });

    tests.push_back({
        "Duplicates and Negatives",
        { -10, -3, 5, -3, 0, 8, 8, 5, 2, 0 }
        });

    tests.push_back({
        "Integer Boundaries",
        {
            std::numeric_limits<int>::max(),
            0,
            std::numeric_limits<int>::min(),
            -1,
            1
        }
        });

    // 较长的升序数组
    std::vector<int> ascending;
    for (int i = 0; i < 2000; i++) {
        ascending.push_back(i);
    }

    tests.push_back({
        "Large Ascending",
        ascending
        });

    // 较长的逆序数组
    std::vector<int> descending = ascending;
    std::reverse(descending.begin(), descending.end());

    tests.push_back({
        "Large Descending",
        descending
        });

    return tests;
}

// 生成随机测试数据
std::vector<TestCase> createRandomTests() {
    std::vector<TestCase> tests;

    std::mt19937 gen(20261206);

    std::uniform_int_distribution<int> sizeDist(0, 256);
    std::uniform_int_distribution<int> valueDist(-1000, 1000);

    const int testCount = 1000;

    for (int i = 0; i < testCount; i++) {
        int n = sizeDist(gen);

        std::vector<int> values;

        for (int j = 0; j < n; j++) {
            values.push_back(valueDist(gen));
        }

        tests.push_back({
            "Random " + std::to_string(i + 1),
            values
            });
    }

    return tests;
}

// 测试单个排序算法
void testSorter(
    const Sorter& sorter,
    const std::vector<TestCase>& basicTests,
    const std::vector<TestCase>& randomTests,
    const TestCase& largeRandomTest
) {
    std::cout << "\n================================\n";
    std::cout << "Testing: " << sorter.name << '\n';
    std::cout << "================================\n";

    // 基础测试
    for (const auto& test : basicTests) {
        runOneCase(sorter, test);
    }

    // 随机测试
    for (const auto& test : randomTests) {
        runOneCase(sorter, test, false);
    }

    std::cout << "[PASS] Random Tests: "
        << randomTests.size() << " cases\n";

    // 大规模随机测试
    runOneCase(sorter, largeRandomTest);

    std::cout << "[PASS] All tests for "
        << sorter.name << '\n';
}

int main() {

    // 三种排序算法
    std::vector<Sorter> sorters = {
        {
            "Merge Sort",
            &sorting::mergeSorting::mergeSort<int>
        },
        {
            "Quick Sort",
            &sorting::quickSorting::quickSort<int>
        },
        {
            "Heap Sort",
            &sorting::heapSorting::heapSort<int>
        }
    };

    // 预先生成测试数据，保证三种算法接受相同的输入
    std::vector<TestCase> basicTests = createBasicTests();
    std::vector<TestCase> randomTests = createRandomTests();

    // 大规模随机数组：20000 个元素
    std::mt19937 gen(98765);
    std::uniform_int_distribution<int> valueDist(-100000, 100000);

    std::vector<int> largeValues;

    for (int i = 0; i < 20000; i++) {
        largeValues.push_back(valueDist(gen));
    }

    TestCase largeRandomTest = {
        "Large Random Test (20000 elements)",
        largeValues
    };

    // 依次测试三种排序算法
    for (const auto& sorter : sorters) {
        testSorter(
            sorter,
            basicTests,
            randomTests,
            largeRandomTest
        );
    }

    std::cout << "\n================================\n";
    std::cout << "       ALL TESTS PASSED!\n";
    std::cout << "================================\n";

    return 0;
}
