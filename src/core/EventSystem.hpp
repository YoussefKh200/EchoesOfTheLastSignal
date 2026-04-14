#pragma once

#include <vector>
#include <functional>
#include <unordered_map>
#include "Types.hpp"

namespace echo {

using EventId = uint;
using ListenerId = uint;
using EventCallback = std::function<void(const void*)>;

enum class EventType {
    PlayerDamaged,
    PlayerHealed,
    EnemyKilled,
    ItemCollected,
    LevelLoaded,
    DoorUnlocked,
    SignalDetected,
    GameSaved,
    GameLoaded,
    EditorModeToggled,
    Custom
};

class EventSystem {
public:
    static EventSystem& instance() {
        static EventSystem inst;
        return inst;
    }

    ListenerId subscribe(EventType type, EventCallback cb) {
        ListenerId id = nextId();
        listeners[type].push_back({id, cb});
        return id;
    }

    void unsubscribe(EventType type, ListenerId id) {
        auto& list = listeners[type];
        list.erase(std::remove_if(list.begin(), list.end(),
            [id](const auto& l){ return l.first == id; }), list.end());
    }

    void emit(EventType type, const void* data = nullptr) {
        for (auto& [id, cb] : listeners[type]) {
            cb(data);
        }
    }

    template<typename T>
    void emitTyped(EventType type, const T& data) {
        emit(type, &data);
    }

private:
    EventSystem() = default;
    std::unordered_map<EventType, std::vector<std::pair<ListenerId, EventCallback>>> listeners;
};

} // namespace echo
