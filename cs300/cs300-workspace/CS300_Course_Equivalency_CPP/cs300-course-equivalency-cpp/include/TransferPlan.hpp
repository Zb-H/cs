#pragma once

#include <cstddef>
#include <memory>
#include <ostream>
#include <vector>

// Abstract Data Type interface, as requested by the CS 300 design milestone.
class ITransferPlan {
public:
    virtual ~ITransferPlan() = default;
    virtual bool add(std::size_t recordId) = 0;
    virtual bool remove(std::size_t recordId) = 0;
    virtual bool contains(std::size_t recordId) const = 0;
    virtual std::vector<std::size_t> items() const = 0;
    virtual std::size_t size() const = 0;
};

// A singly linked list implemented without std::list.
class LinkedTransferPlan final : public ITransferPlan {
public:
    bool add(std::size_t recordId) override;
    bool remove(std::size_t recordId) override;
    bool contains(std::size_t recordId) const override;
    std::vector<std::size_t> items() const override;
    std::size_t size() const override { return size_; }
private:
    struct Node {
        explicit Node(std::size_t id) : recordId(id) {}
        std::size_t recordId;
        std::unique_ptr<Node> next;
    };
    std::unique_ptr<Node> head_;
    std::size_t size_ = 0;
};
