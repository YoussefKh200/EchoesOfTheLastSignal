-- Enemy Behavior Script
-- Example Lua script for enemy AI

function onSpawn(enemy)
    print("Enemy spawned")
end

function onUpdate(enemy, dt)
    -- Called every frame
    local x, y = Entity.getPosition(enemy)
    if x < 100 then
        Entity.setVelocity(enemy, 50, 0)
    else
        Entity.setVelocity(enemy, -50, 0)
    end
end

function onSeePlayer(enemy)
    -- Called when enemy detects player
    print("Player spotted!")
end

function onAttack(enemy)
    -- Called when enemy attacks
    print("Enemy attacking!")
end

function onDeath(enemy)
    -- Called when enemy dies
    print("Enemy defeated!")
    Entity.destroy(enemy)
end
