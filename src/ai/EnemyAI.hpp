#pragma once

#include "BehaviorTree.hpp"
#include "../ecs/Component.hpp"
#include "../core/Types.hpp"
#include <cmath>

namespace echo {

class EnemyAI {
public:
    static BehaviorTree createPatrolChaseAttack() {
        BehaviorTree tree;
        auto root = std::make_unique<BTSelector>();

        // Chase sequence
        auto chaseSeq = std::make_unique<BTSequence>();
        chaseSeq->addChild(std::make_unique<BTCondition>(
            [](Entity* e) { return canSeePlayer(e); }));
        chaseSeq->addChild(std::make_unique<BTAction>(
            [](Entity* e, float dt) { return chasePlayer(e, dt) ? BTStatus::Running : BTStatus::Success; }));

        // Patrol sequence
        auto patrolSeq = std::make_unique<BTSequence>();
        patrolSeq->addChild(std::make_unique<BTAction>(
            [](Entity* e, float dt) { return patrol(e, dt) ? BTStatus::Running : BTStatus::Success; }));

        // Attack when in range
        auto attackSeq = std::make_unique<BTSequence>();
        attackSeq->addChild(std::make_unique<BTCondition>(
            [](Entity* e) { return playerInRange(e); }));
        attackSeq->addChild(std::make_unique<BTAction>(
            [](Entity* e, float dt) { return attack(e, dt); }));

        root->addChild(std::move(attackSeq));
        root->addChild(std::move(chaseSeq));
        root->addChild(std::move(patrolSeq));

        tree.setRoot(std::move(root));
        return tree;
    }

    static bool canSeePlayer(Entity* enemy) {
        if (!playerEntity) return false;
        auto& enemyTrans = enemy->getComponent<TransformComponent>();
        auto& playerTrans = playerEntity->getComponent<TransformComponent>();
        float dist = std::sqrt(
            std::pow(playerTrans.position.x - enemyTrans.position.x, 2) +
            std::pow(playerTrans.position.y - enemyTrans.position.y, 2));
        return dist < 400.0f; // Vision range
    }

    static bool playerInRange(Entity* enemy) {
        if (!playerEntity) return false;
        auto& enemyTrans = enemy->getComponent<TransformComponent>();
        auto& playerTrans = playerEntity->getComponent<TransformComponent>();
        float dist = std::sqrt(
            std::pow(playerTrans.position.x - enemyTrans.position.x, 2) +
            std::pow(playerTrans.position.y - enemyTrans.position.y, 2));
        return dist < 100.0f; // Attack range
    }

    static bool chasePlayer(Entity* enemy, float dt) {
        if (!playerEntity) return true;
        auto& trans = enemy->getComponent<TransformComponent>();
        auto& playerTrans = playerEntity->getComponent<TransformComponent>();

        Vec2 dir = playerTrans.position - trans.position;
        float len = dir.length();
        if (len > 0) dir = dir * (1.0f / len);

        trans.velocity = dir * 150.0f; // Chase speed
        return len > 50.0f; // Keep chasing if far
    }

    static bool patrol(Entity* enemy, float dt) {
        auto& trans = enemy->getComponent<TransformComponent>();
        auto& ai = enemy->getComponent<AIComponent>();

        // Simple patrol: move back and forth
        float* patrolDir = (float*)ai.scriptData;
        if (!patrolDir) {
            ai.scriptData = new float(1.0f);
            patrolDir = (float*)ai.scriptData;
        }

        trans.velocity.x = *patrolDir * 50.0f;
        *patrolDir = -*patrolDir; // Reverse direction periodically
        return true;
    }

    static BTStatus attack(Entity* enemy, float dt) {
        // Attack logic - damage player
        static float attackCooldown = 0;
        if (attackCooldown <= 0 && playerEntity) {
            auto& playerHealth = playerEntity->getComponent<HealthComponent>();
            playerHealth.takeDamage(10);
            attackCooldown = 1.0f;
            return BTStatus::Success;
        }
        attackCooldown -= dt;
        return BTStatus::Running;
    }

    static void setPlayerEntity(Entity* e) { playerEntity = e; }
    static Entity* getPlayerEntity() { return playerEntity; }

private:
    static Entity* playerEntity;
};

} // namespace echo
