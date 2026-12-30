#include "TransferPlan.hpp"

bool LinkedTransferPlan::contains(std::size_t id) const {
    for (Node* current = head_.get(); current; current = current->next.get())
        if (current->recordId == id) return true;
    return false;
}

bool LinkedTransferPlan::add(std::size_t id) {
    if (contains(id)) return false;
    auto node = std::make_unique<Node>(id);
    if (!head_) head_ = std::move(node);
    else {
        Node* current = head_.get();
        while (current->next) current = current->next.get();
        current->next = std::move(node);
    }
    ++size_;
    return true;
}

bool LinkedTransferPlan::remove(std::size_t id) {
    std::unique_ptr<Node>* link = &head_;
    while (*link && (*link)->recordId != id) link = &((*link)->next);
    if (!*link) return false;
    *link = std::move((*link)->next);
    --size_;
    return true;
}

std::vector<std::size_t> LinkedTransferPlan::items() const {
    std::vector<std::size_t> result;
    result.reserve(size_);
    for (Node* current = head_.get(); current; current = current->next.get())
        result.push_back(current->recordId);
    return result;
}
