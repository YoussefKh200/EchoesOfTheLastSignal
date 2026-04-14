-- Level Events Script
-- Handles scripted events and triggers

local eventQueue = {}

function onLevelLoad()
    print("Level loaded - setting up events")
end

function onDoorUnlock(doorId)
    print("Door " .. doorId .. " unlocked")
end

function onPlayerEnterArea(areaId)
    print("Player entered area: " .. areaId)
    -- Could spawn enemies, trigger cutscenes, etc.
end

function onBossPhaseChange(phase)
    if phase == 1 then
        print("Boss phase 1: Aggressive")
    elseif phase == 2 then
        print("Boss phase 2: Enraged")
    elseif phase == 3 then
        print("Boss phase 3: Desperate")
    end
end

function queueEvent(eventType, delay, data)
    table.insert(eventQueue, {
        type = eventType,
        time = os.time() + delay,
        data = data
    })
end

function update(dt)
    local now = os.time()
    for i, event in ipairs(eventQueue) do
        if now >= event.time then
            triggerEvent(event.type, event.data)
            table.remove(eventQueue, i)
        end
    end
end

function triggerEvent(eventType, data)
    print("Event triggered: " .. eventType)
end
