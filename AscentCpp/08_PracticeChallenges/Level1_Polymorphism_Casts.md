# Practice Challenges: Level 1 — Polymorphism, Ownership, and Casts

## Challenge 1: The Zero-Overhead Expression Tree Clone

### Problem Statement

In an automated pricing engine, trading formulas are modeled as a polymorphic abstract syntax tree rooted at `Node`.

1. The base class `Node` declares:
   - `virtual Node* clone() const = 0;`
   - `virtual double eval() const = 0;`
   - `virtual ~Node() = default;`
2. `ConstantNode` holds a `double value`. Overrides `ConstantNode* clone() const override` with a covariant return type.
3. `BinaryOpNode` holds a `char op` (`+`, `-`, `*`), `std::unique_ptr<Node> left`, and `std::unique_ptr<Node> right`. Overrides `BinaryOpNode* clone() const override`.
4. Cloning a `BinaryOpNode` must recursively deep-copy both child subtrees using their `clone()` functions without memory leaks.
5. In `main`, build an expression `(5.0 + 3.0) * 2.0`, clone it, destroy the original expression tree, and evaluate the clone.

### Constraints & Invariants

- Zero raw `delete` statements in user code.
- Cloning must work purely through smart pointers and covariant raw returns.

---

### Progressive Hints

<details>

<summary>Hint 1: Covariant Return Pattern</summary>
The derived class `BinaryOpNode::clone()` returns `BinaryOpNode*`, but internally it must construct new `std::unique_ptr<Node>` for its children:
`std::unique_ptr<Node>{left_->clone()}`.
</details>

<details>
<summary>Hint 2: Copy Constructor for BinaryOpNode</summary>
Define a copy constructor for `BinaryOpNode`:
```cpp
BinaryOpNode(const BinaryOpNode& other)
    : op_{other.op_},
      left_{other.left_ ? other.left_->clone() : nullptr},
      right_{other.right_ ? other.right_->clone() : nullptr} {}
```
Then `clone()` is simply `return new BinaryOpNode(*this);`.
</details>

---

### Reference Solution
<details>
<summary>Click to view solution</summary>

```cpp
#include <iostream>
#include <memory>
#include <utility>

struct Node {
    virtual ~Node() = default;
    virtual Node* clone() const = 0;
    virtual double eval() const = 0;
};

struct ConstantNode : Node {
    double val;
    explicit ConstantNode(double v) : val{v} {}
    ConstantNode* clone() const override { return new ConstantNode(*this); }
    double eval() const override { return val; }
};

struct BinaryOpNode : Node {
    char op;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    BinaryOpNode(char o, std::unique_ptr<Node> l, std::unique_ptr<Node> r)
        : op{o}, left{std::move(l)}, right{std::move(r)} {}

    BinaryOpNode(const BinaryOpNode& other)
        : op{other.op},
          left{other.left ? other.left->clone() : nullptr},
          right{other.right ? other.right->clone() : nullptr} {}

    BinaryOpNode* clone() const override { return new BinaryOpNode(*this); }

    double eval() const override {
        double l = left->eval();
        double r = right->eval();
        if (op == '+') return l + r;
        if (op == '-') return l - r;
        if (op == '*') return l * r;
        return 0.0;
    }
};

int main() {
    auto original = std::make_unique<BinaryOpNode>(
        '*',
        std::make_unique<BinaryOpNode>('+', std::make_unique<ConstantNode>(5.0), std::make_unique<ConstantNode>(3.0)),
        std::make_unique<ConstantNode>(2.0)
    );

    std::unique_ptr<Node> copy{original->clone()};
    original.reset(); // Destroy original

    std::cout << "Clone Result: " << copy->eval() << '\n'; // 16.0
}
```
</details>
