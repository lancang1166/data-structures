//让chatGPT写的测试代码
//显然chatGPT比我聪明和强大多了
//不管怎么说测试代码这种东西我是真写不好

#include <iostream>
#include <climits>
#include <cstdlib>
#include <cmath>
#include <string>

#include "ScapegoatTree.h"

#include <algorithm>
#include <numeric>
#include <random>
#include <set>
#include <vector>


using namespace std;

// 检查 BST 顺序、父节点指针，并统计节点数量
bool checkNode(
    BTNode<int>* node,
    BTNode<int>* expectedParent,
    long long lowerBound,
    long long upperBound,
    int& count
) {
    if (node == nullptr) {
        return true;
    }

    // 检查父指针
    if (node->parent != expectedParent) {
        return false;
    }

    // 检查 BST 顺序
    if (node->data <= lowerBound ||
        node->data >= upperBound) {
        return false;
    }

    count++;

    return
        checkNode(
            node->leftChild,
            node,
            lowerBound,
            node->data,
            count
        )
        &&
        checkNode(
            node->rightChild,
            node,
            node->data,
            upperBound,
            count
        );
}


void validateTree(
    ScapegoatTree<int>& tree,
    const string& stage,
    bool showResult = true
) {
    int count = 0;

    bool structureValid = checkNode(
        tree.getRoot(),
        nullptr,
        LLONG_MIN,
        LLONG_MAX,
        count
    );

    auto fail = [&](const string& reason) {
        cerr << "\n[FAILED] " << stage << '\n';
        cerr << "Reason: " << reason << '\n';
        tree.print(cerr);
        exit(EXIT_FAILURE);
        };

    // 1. BST 顺序和父子指针
    if (!structureValid) {
        fail("BST ordering or parent-child pointers are incorrect.");
    }

    // 2. 节点数量
    if (count != tree.getSize()) {
        fail("Actual node count does not match size.");
    }

    int n = tree.getSize();
    int q = tree.getMaxNodeCount();

    // 3. 检查 q 与 n 的关系
    if (q < n || q > 2LL * n) {
        fail("The relationship n <= q <= 2n is violated.");
    }

    // 4. 检查高度
    int h = tree.height(tree.getRoot());

    if (n == 0) {
        if (q != 0 || h != -1) {
            fail("Empty tree should have q=0 and height=-1.");
        }
    }
    else {
        double heightLimit =
            log(static_cast<double>(q)) / log(1.5);

        if (h > heightLimit + 1e-10) {
            fail("Tree height exceeds the scapegoat tree bound.");
        }
    }

    if (showResult) {
        cout << "[OK] " << stage
            << " | n=" << n
            << " | q=" << q
            << " | height=" << h
            << '\n';
    }
}

void requireTest(
    bool condition,
    const string& message,
    ScapegoatTree<int>& tree
) {
    if (!condition) {
        cerr << "\n[TEST FAILED] " << message << '\n';
        tree.print(cerr);
        exit(EXIT_FAILURE);
    }
}

// 测试一：递增插入、重复插入、删除
void testAscending() {

    cout << "\n========== Test 1: Ascending ==========\n";

    ScapegoatTree<int> tree;

    // 递增插入 1~31
    for (int i = 1; i <= 31; i++) {
        requireTest(
            tree.add(i),
            "Ascending insertion failed.",
            tree
        );

        validateTree(tree, "Ascending insertion", false);
    }

    validateTree(tree, "After ascending insertion");

    cout << "\nTree after ascending insertion:\n";
    tree.print();


    // 测试重复插入
    int oldSize = tree.getSize();
    int oldQ = tree.getMaxNodeCount();

    requireTest(
        !tree.add(15),
        "Duplicate insertion should return false.",
        tree
    );

    requireTest(
        tree.getSize() == oldSize,
        "Duplicate insertion changed size.",
        tree
    );

    requireTest(
        tree.getMaxNodeCount() == oldQ,
        "Duplicate insertion changed q.",
        tree
    );

    validateTree(tree, "After duplicate insertion");


    // 逐个删除 1~20
    for (int i = 1; i <= 20; i++) {
        requireTest(
            tree.remove(i),
            "Deletion failed.",
            tree
        );

        validateTree(tree, "Ascending deletion", false);
    }

    validateTree(tree, "After ascending deletion");

    cout << "\nTree after deleting 1~20:\n";
    tree.print();

    // 删除一个不存在的元素
    requireTest(
        !tree.remove(1000),
        "Removing a nonexistent element should return false.",
        tree
    );

    validateTree(tree, "After removing nonexistent element");

    cout << "[PASS] Ascending test\n";
}


// 测试二：递减插入
void testDescending() {

    cout << "\n========== Test 2: Descending ==========\n";

    ScapegoatTree<int> tree;

    for (int i = 31; i >= 1; i--) {

        requireTest(
            tree.add(i),
            "Descending insertion failed.",
            tree
        );

        validateTree(tree, "Descending insertion", false);
    }

    validateTree(tree, "After descending insertion");

    tree.print();

    cout << "[PASS] Descending test\n";
}


// 测试三：随机操作，并与 std::set 对照
void testRandomOperations() {

    cout << "\n========== Test 3: Random Operations ==========\n";

    ScapegoatTree<int> tree;
    set<int> reference;

    mt19937 gen(20261107);

    uniform_int_distribution<int> valueDist(-300, 300);
    uniform_int_distribution<int> operationDist(0, 1);

    const int OPERATIONS = 3000;

    for (int i = 0; i < OPERATIONS; i++) {

        int x = valueDist(gen);
        int operation = operationDist(gen);

        if (operation == 0) {

            // 随机插入
            bool expected = reference.insert(x).second;
            bool actual = tree.add(x);

            requireTest(
                actual == expected,
                "Insertion result differs from std::set.",
                tree
            );

        }
        else {

            // 随机删除
            bool expected = reference.erase(x) != 0;
            bool actual = tree.remove(x);

            requireTest(
                actual == expected,
                "Deletion result differs from std::set.",
                tree
            );
        }

        // 每次操作后检查树结构
        validateTree(tree, "Random operation", false);

        // 每隔 100 次操作检查完整的中序结果
        if ((i + 1) % 100 == 0) {

            vector<int> inorder;

            tree.inorderTraverse_recursion(
                tree.getRoot(),
                [&](BTNode<int>* node) {
                    inorder.push_back(node->data);
                }
            );

            vector<int> expected(
                reference.begin(),
                reference.end()
            );

            requireTest(
                inorder == expected,
                "Inorder traversal differs from std::set.",
                tree
            );

            cout << "[OK] " << i + 1
                << "/" << OPERATIONS
                << " operations"
                << " | size=" << tree.getSize()
                << " | q=" << tree.getMaxNodeCount()
                << '\n';
        }
    }

    validateTree(tree, "After random operations");

    // 最后将所有剩余元素删除
    for (int x : reference) {
        requireTest(
            tree.remove(x),
            "Final cleanup deletion failed.",
            tree
        );

        validateTree(tree, "Final cleanup", false);
    }

    reference.clear();

    validateTree(tree, "After removing all elements");

    requireTest(
        tree.getRoot() == nullptr,
        "Root should be nullptr after removing all elements.",
        tree
    );

    cout << "[PASS] Random operation test\n";
}


int main() {

    testAscending();

    testDescending();

    testRandomOperations();

    cout << "\n====================================\n";
    cout << "ALL TESTS PASSED!\n";
    cout << "====================================\n";

    return 0;
}