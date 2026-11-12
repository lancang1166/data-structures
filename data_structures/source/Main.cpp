
#include "RedBlackTree.h"

#include <iostream>
#include <set>
#include <vector>
#include <queue>
#include <unordered_set>
#include <random>
#include <string>
#include <limits>
#include <cstdlib>

using Node = RBBTNode<int>;
using Tree = RedBlackTree<int>;


// ============================================================
// 基础辅助函数
// ============================================================

bool isRed(Node* node) {
    return node != nullptr &&
        node->color == NodeColor::Red;
}

bool isBlack(Node* node) {
    return node == nullptr ||
        node->color == NodeColor::Black;
}


// ============================================================
// 递归验证树的结构与红黑性质
//
// blackHeight:
//   从当前节点到外部空节点的黑色节点数量。
//   nullptr 作为黑色外部节点，黑高记为 1。
// ============================================================

bool validateNode(
    Node* node,
    Node* expectedParent,
    long long lower,
    long long upper,
    int& blackHeight,
    int& nodeCount,
    std::unordered_set<Node*>& visited,
    std::string& error
) {
    // 外部空节点
    if (node == nullptr) {
        blackHeight = 1;
        return true;
    }

    // 检查是否出现环，或者一个节点被多个位置引用
    if (!visited.insert(node).second) {
        error = "发现重复节点指针或树结构中存在环";
        return false;
    }

    // 检查 parent 指针
    if (node->parent != expectedParent) {
        error = "parent 指针与实际父子关系不一致";
        return false;
    }

    // 检查 BST 有序性
    long long value = static_cast<long long>(node->data);

    if (value <= lower || value >= upper) {
        error = "BST 有序性被破坏，节点值为 " +
            std::to_string(node->data);
        return false;
    }

    // 真实节点不应该处于 DoubleBlack 状态
    if (node->color != NodeColor::Red &&
        node->color != NodeColor::Black) {

        error = "发现真实节点处于非正常颜色状态";
        return false;
    }

    // 检查红色节点不能有红色孩子
    if (node->color == NodeColor::Red) {

        if (isRed(node->leftChild) ||
            isRed(node->rightChild)) {

            error = "出现连续红色节点，节点值为 " +
                std::to_string(node->data);
            return false;
        }
    }

    // 检查 ODS 左倾性质：
    // 左孩子为黑色时，右孩子也必须为黑色
    if (isBlack(node->leftChild) &&
        isRed(node->rightChild)) {

        error = "左倾性质被破坏，节点值为 " +
            std::to_string(node->data);
        return false;
    }

    int leftBlackHeight = 0;
    int rightBlackHeight = 0;

    // 检查左子树
    if (!validateNode(
        node->leftChild,
        node,
        lower,
        value,
        leftBlackHeight,
        nodeCount,
        visited,
        error
    )) {
        return false;
    }

    // 检查右子树
    if (!validateNode(
        node->rightChild,
        node,
        value,
        upper,
        rightBlackHeight,
        nodeCount,
        visited,
        error
    )) {
        return false;
    }

    // 检查左右子树黑高是否一致
    if (leftBlackHeight != rightBlackHeight) {
        error = "黑高不一致，节点值为 " +
            std::to_string(node->data) +
            "，左黑高=" +
            std::to_string(leftBlackHeight) +
            "，右黑高=" +
            std::to_string(rightBlackHeight);
        return false;
    }

    ++nodeCount;

    blackHeight = leftBlackHeight;

    if (node->color == NodeColor::Black) {
        ++blackHeight;
    }

    return true;
}


// ============================================================
// 中序遍历，用于与 std::set 对照
// ============================================================

void collectInorder(
    Node* node,
    std::vector<int>& result
) {
    if (node == nullptr) {
        return;
    }

    collectInorder(node->leftChild, result);

    result.push_back(node->data);

    collectInorder(node->rightChild, result);
}


// ============================================================
// 验证整棵树
// ============================================================

bool validateTree(
    const Tree& tree,
    const std::set<int>& reference,
    std::string& error
) {
    Node* root = tree.getRoot();

    // 检查 size
    if (tree.getSize() != static_cast<int>(reference.size())) {
        error = "getSize() 与 std::set 的元素数量不一致";
        return false;
    }

    // 空树
    if (root == nullptr) {
        if (tree.getSize() != 0 || !reference.empty()) {
            error = "根节点为空，但 size 或参考集合非空";
            return false;
        }

        return true;
    }

    // 根节点必须没有父节点
    if (root->parent != nullptr) {
        error = "根节点的 parent 不为空";
        return false;
    }

    // 根节点必须为黑色
    if (root->color != NodeColor::Black) {
        error = "根节点不是黑色";
        return false;
    }

    std::unordered_set<Node*> visited;

    int blackHeight = 0;
    int actualCount = 0;

    if (!validateNode(
        root,
        nullptr,
        std::numeric_limits<long long>::lowest(),
        std::numeric_limits<long long>::max(),
        blackHeight,
        actualCount,
        visited,
        error
    )) {
        return false;
    }

    // 检查实际节点数
    if (actualCount != tree.getSize()) {
        error = "实际可达节点数量与 size 不一致";
        return false;
    }

    // 最后比较中序遍历结果
    std::vector<int> actual;
    collectInorder(root, actual);

    std::vector<int> expected(
        reference.begin(),
        reference.end()
    );

    if (actual != expected) {
        error = "中序遍历结果与 std::set 不一致";
        return false;
    }

    return true;
}


// ============================================================
// 测试失败时输出树
// ============================================================

void fail(
    Tree& tree,
    const std::string& message
) {
    std::cerr << "\n\n========== TEST FAILED ==========\n";
    std::cerr << message << '\n';

    tree.print();

    std::exit(EXIT_FAILURE);
}


// ============================================================
// 每次操作后的检查
// ============================================================

void verifyOrFail(
    Tree& tree,
    const std::set<int>& reference,
    const std::string& operation
) {
    std::string error;

    if (!validateTree(tree, reference, error)) {
        fail(
            tree,
            operation + "\n检查失败：" + error
        );
    }
}


// ============================================================
// 确定性测试场景
// ============================================================

void runScenario(
    const std::string& name,
    const std::vector<int>& insertSequence,
    const std::vector<int>& removeSequence
) {
    std::cout << "\n\n===== Scenario: "
        << name
        << " =====\n";

    Tree tree;
    std::set<int> reference;

    verifyOrFail(tree, reference, "初始空树");

    // ----------------------
    // 插入测试
    // ----------------------

    int step = 0;

    for (int x : insertSequence) {

        bool expected = reference.insert(x).second;
        bool actual = tree.add(x);

        if (actual != expected) {
            fail(
                tree,
                "插入返回值错误，x=" + std::to_string(x)
            );
        }

        verifyOrFail(
            tree,
            reference,
            "插入 x=" + std::to_string(x) +
            "，step=" + std::to_string(++step)
        );
    }

    // 重复插入测试
    if (!insertSequence.empty()) {

        int x = insertSequence.front();

        if (tree.add(x) != false) {
            fail(tree, "重复插入没有正确返回 false");
        }

        verifyOrFail(tree, reference, "重复插入测试");
    }

    // 删除不存在的元素
    if (tree.remove(1000000000) != false) {
        fail(tree, "删除不存在的元素没有正确返回 false");
    }

    verifyOrFail(tree, reference, "删除不存在元素测试");

    // ----------------------
    // 删除测试
    // ----------------------

    step = 0;

    for (int x : removeSequence) {

        bool expected = (reference.erase(x) != 0);
        bool actual = tree.remove(x);

        if (actual != expected) {
            fail(
                tree,
                "删除返回值错误，x=" + std::to_string(x)
            );
        }

        verifyOrFail(
            tree,
            reference,
            "删除 x=" + std::to_string(x) +
            "，step=" + std::to_string(++step)
        );
    }

    // 把剩余节点全部删除
    std::vector<int> remaining(
        reference.begin(),
        reference.end()
    );

    for (int x : remaining) {

        if (!tree.remove(x)) {
            fail(
                tree,
                "清空阶段删除失败，x=" + std::to_string(x)
            );
        }

        reference.erase(x);

        verifyOrFail(
            tree,
            reference,
            "清空阶段删除 x=" + std::to_string(x)
        );
    }

    if (tree.getSize() != 0 || tree.getRoot() != nullptr) {
        fail(tree, "清空后树没有正确变为空树");
    }

    std::cout << "[PASS] " << name << '\n';
}


// ============================================================
// 随机操作测试
// ============================================================

void runRandomTest() {

    std::cout << "\n\n===== Random Test =====\n";

    Tree tree;
    std::set<int> reference;

    std::mt19937 generator(20261113);

    std::uniform_int_distribution<int> valueDist(-250, 250);
    std::bernoulli_distribution addDist(0.55);

    const int operationCount = 10000;

    verifyOrFail(tree, reference, "随机测试初始状态");

    for (int step = 1; step <= operationCount; ++step) {

        int x = valueDist(generator);

        if (addDist(generator)) {

            bool expected = reference.insert(x).second;
            bool actual = tree.add(x);

            if (actual != expected) {
                fail(
                    tree,
                    "随机插入返回值错误，step=" +
                    std::to_string(step) +
                    "，x=" + std::to_string(x)
                );
            }

        }
        else {

            bool expected = (reference.erase(x) != 0);
            bool actual = tree.remove(x);

            if (actual != expected) {
                fail(
                    tree,
                    "随机删除返回值错误，step=" +
                    std::to_string(step) +
                    "，x=" + std::to_string(x)
                );
            }
        }

        verifyOrFail(
            tree,
            reference,
            "随机操作 step=" + std::to_string(step) +
            "，x=" + std::to_string(x)
        );
    }

    // 最后清空
    std::vector<int> remaining(
        reference.begin(),
        reference.end()
    );

    for (int x : remaining) {
        tree.remove(x);
        reference.erase(x);

        verifyOrFail(
            tree,
            reference,
            "随机测试最终清空 x=" + std::to_string(x)
        );
    }

    std::cout << "[PASS] Random Test: "
        << operationCount
        << " operations\n";
}


// ============================================================
// Main
// ============================================================

int main() {

    try {

        // 1. 专门测试左右折线及小规模结构
        runScenario(
            "Inner Turns",
            { 2, 0, 1, 4, 3, 5, 8, 6, 7, 12, 10, 11 },
            { 2, 8, 0, 12, 5, 1, 7, 3, 11, 4, 6, 10 }
        );


        // 2. 递增插入
        std::vector<int> ascending;

        for (int i = 0; i < 64; ++i) {
            ascending.push_back(i);
        }

        runScenario(
            "Ascending Insertion",
            ascending,
            ascending
        );


        // 3. 递减插入
        std::vector<int> descending;

        for (int i = 63; i >= 0; --i) {
            descending.push_back(i);
        }

        runScenario(
            "Descending Insertion",
            descending,
            descending
        );


        // 4. 递增插入，交替删除两端
        std::vector<int> alternatingRemoval;

        for (int i = 0; i < 32; ++i) {
            alternatingRemoval.push_back(i);
            alternatingRemoval.push_back(63 - i);
        }

        runScenario(
            "Alternating Deletion",
            ascending,
            alternatingRemoval
        );


        // 5. 随机混合操作
        runRandomTest();


        std::cout << "\n\n================================\n";
        std::cout << "ALL TESTS PASSED!\n";
        std::cout << "================================\n";

    }
    catch (const std::exception& e) {

        std::cerr << "Exception: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
