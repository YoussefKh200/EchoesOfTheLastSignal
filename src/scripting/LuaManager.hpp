#pragma once

extern "C" {
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
}
#include <string>
#include <unordered_map>
#include "../ecs/Entity.hpp"

namespace echo {

class LuaManager {
public:
    static LuaManager& instance() {
        static LuaManager inst;
        return inst;
    }

    lua_State* getState() const { return L; }

    bool loadScript(const std::string& path) {
        if (luaL_dofile(L, path.c_str()) != LUA_OK) {
            LOG_ERROR("Lua error: " + std::string(lua_tostring(L, -1)));
            lua_pop(L, 1);
            return false;
        }
        return true;
    }

    bool executeString(const std::string& code) {
        if (luaL_dostring(L, code.c_str()) != LUA_OK) {
            LOG_ERROR("Lua error: " + std::string(lua_tostring(L, -1)));
            lua_pop(L, 1);
            return false;
        }
        return true;
    }

    // Call a Lua function with entity pointer
    void callEntityFunc(const std::string& funcName, Entity* entity) {
        lua_getglobal(L, funcName.c_str());
        if (lua_isfunction(L, -1)) {
            lua_pushlightuserdata(L, entity);
            lua_pcall(L, 1, 0, 0);
        } else {
            lua_pop(L, 1);
        }
    }

    void callUpdate(float dt) {
        lua_getglobal(L, "update");
        if (lua_isfunction(L, -1)) {
            lua_pushnumber(L, dt);
            lua_pcall(L, 1, 0, 0);
        } else {
            lua_pop(L, 1);
        }
    }

    // Register C++ functions for Lua
    void registerEntityAPI() {
        static const luaL_Reg entityLib[] = {
            {"move", entity_move},
            {"getPosition", entity_getPosition},
            {"setPosition", entity_setPosition},
            {"getVelocity", entity_getVelocity},
            {"setVelocity", entity_setVelocity},
            {"takeDamage", entity_takeDamage},
            {"heal", entity_heal},
            {"destroy", entity_destroy},
            {nullptr, nullptr}
        };
        luaL_newlib(L, entityLib);
        lua_setglobal(L, "Entity");
    }

    void initialize() {
        luaL_openlibs(L);
        registerEntityAPI();
    }

private:
    LuaManager() { L = luaL_newstate(); initialize(); }
    ~LuaManager() { lua_close(L); }

    lua_State* L;

    // Lua bindings
    static int entity_move(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        float vx = (float)lua_tonumber(L, 2);
        float vy = (float)lua_tonumber(L, 3);
        if (e && e->hasComponent<TransformComponent>()) {
            e->getComponent<TransformComponent>().velocity = {vx, vy};
        }
        return 0;
    }

    static int entity_getPosition(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        if (e && e->hasComponent<TransformComponent>()) {
            auto& t = e->getComponent<TransformComponent>();
            lua_pushnumber(L, t.position.x);
            lua_pushnumber(L, t.position.y);
            return 2;
        }
        return 0;
    }

    static int entity_setPosition(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        float x = (float)lua_tonumber(L, 2);
        float y = (float)lua_tonumber(L, 3);
        if (e && e->hasComponent<TransformComponent>()) {
            e->getComponent<TransformComponent>().position = {x, y};
        }
        return 0;
    }

    static int entity_getVelocity(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        if (e && e->hasComponent<TransformComponent>()) {
            auto& t = e->getComponent<TransformComponent>();
            lua_pushnumber(L, t.velocity.x);
            lua_pushnumber(L, t.velocity.y);
            return 2;
        }
        return 0;
    }

    static int entity_setVelocity(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        float vx = (float)lua_tonumber(L, 2);
        float vy = (float)lua_tonumber(L, 3);
        if (e && e->hasComponent<TransformComponent>()) {
            e->getComponent<TransformComponent>().velocity = {vx, vy};
        }
        return 0;
    }

    static int entity_takeDamage(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        int dmg = (int)lua_tonumber(L, 2);
        if (e && e->hasComponent<HealthComponent>()) {
            e->getComponent<HealthComponent>().takeDamage(dmg);
        }
        return 0;
    }

    static int entity_heal(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        int amount = (int)lua_tonumber(L, 2);
        if (e && e->hasComponent<HealthComponent>()) {
            e->getComponent<HealthComponent>().heal(amount);
        }
        return 0;
    }

    static int entity_destroy(lua_State* L) {
        Entity* e = (Entity*)lua_touserdata(L, 1);
        if (e) e->destroy();
        return 0;
    }
};

} // namespace echo
