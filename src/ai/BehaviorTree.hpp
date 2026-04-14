#pragma once

#include <vector>
#include <memory>
#include <string>
#include <functional>
#include "../ecs/Entity.hpp"

namespace echo {

enum class BTStatus { Success, Failure, Running };

class BTNode {
public:
    virtual ~BTNode() = default;
    virtual BTStatus execute(Entity* entity, float dt) = 0;
};

// Selector - tries children until one succeeds
class BTSelector : public BTNode {
public:
    void addChild(std::unique_ptr<BTNode> child) { children.push_back(std::move(child)); }

    BTStatus execute(Entity* entity, float dt) override {
        for (auto& child : children) {
            BTStatus status = child->execute(entity, dt);
            if (status != BTStatus::Failure) return status;
        }
        return BTStatus::Failure;
    }

private:
    std::vector<std::unique_ptr<BTNode>> children;
};

// Sequence - runs children until one fails
class BTSequence : public BTNode {
public:
    void addChild(std::unique_ptr<BTNode> child) { children.push_back(std::move(child)); }

    BTStatus execute(Entity* entity, float dt) override {
        for (auto& child : children) {
            BTStatus status = child->execute(entity, dt);
            if (status != BTStatus::Success) return status;
        }
        return BTStatus::Success;
    }

private:
    std::vector<std::unique_ptr<BTNode>> children;
};

// Condition - checks a predicate
class BTCondition : public BTNode {
public:
    using Predicate = std::function<bool(Entity*)>;
    BTCondition(Predicate p) : predicate(p) {}

    BTStatus execute(Entity* entity, float dt) override {
        return predicate(entity) ? BTStatus::Success : BTStatus::Failure;
    }

private:
    Predicate predicate;
};

// Action - performs an action
class BTAction : public BTNode {
public:
    using ActionFunc = std::function<BTStatus(Entity*, float)>;
    BTAction(ActionFunc f) : action(f) {}

    BTStatus execute(Entity* entity, float dt) override {
        return action(entity, dt);
    }

private:
    ActionFunc action;
};

// BehaviorTree - root holder
class BehaviorTree {
public:
    void setRoot(std::unique_ptr<BTNode> root) { root_ = std::move(root); }

    BTStatus update(Entity* entity, float dt) {
        return root_ ? root_->execute(entity, dt) : BTStatus::Failure;
    }

private:
    std::unique_ptr<BTNode> root_;
};

} // namespace echo
