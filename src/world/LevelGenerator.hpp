#pragma once

#include "PerlinNoise.hpp"
#include "../ecs/EntityManager.hpp"
#include "../core/Types.hpp"
#include <vector>
#include <random>

namespace echo {

enum class TileType { Empty, Floor, Wall, Door, Spawn, Exit, Hazard };

struct Tile {
    TileType type = TileType::Empty;
    int variant = 0;
    bool explored = false;
};

struct LevelData {
    int width, height;
    int tileSize = 32;
    std::vector<Tile> tiles;
    std::vector<std::pair<int, int>> enemySpawns;
    std::pair<int, int> playerSpawn;

    Tile& getTile(int x, int y) {
        return tiles[y * width + x];
    }
    const Tile& getTile(int x, int y) const {
        return tiles[y * width + x];
    }
};

class LevelGenerator {
public:
    LevelGenerator(unsigned int seed = 0) : noise(seed) {
        rng.seed(seed);
    }

    // Cellular automata for cave generation
    LevelData generateCave(int width, int height, float fillProb = 0.45f, int iterations = 4) {
        LevelData level;
        level.width = width;
        level.height = height;
        level.tiles.resize(width * height);

        // Initialize random noise
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                level.getTile(x, y).type = (noise.noise(x * 0.1f, y * 0.1f) + 1) / 2 < fillProb
                    ? TileType::Wall : TileType::Floor;
            }
        }

        // Cellular automata smoothing
        for (int i = 0; i < iterations; i++) {
            level = smoothCave(level);
        }

        // Ensure borders are walls
        for (int x = 0; x < width; x++) {
            level.getTile(x, 0).type = TileType::Wall;
            level.getTile(x, height - 1).type = TileType::Wall;
        }
        for (int y = 0; y < height; y++) {
            level.getTile(0, y).type = TileType::Wall;
            level.getTile(width - 1, y).type = TileType::Wall;
        }

        // Find spawn points
        findSpawnPoints(level);

        return level;
    }

    // Room-based generation for dungeon/roguelike style
    LevelData generateRooms(int width, int height, int minRooms = 5, int maxRooms = 15) {
        LevelData level;
        level.width = width;
        level.height = height;
        level.tiles.resize(width * height);

        // Fill with walls
        for (auto& tile : level.tiles) tile.type = TileType::Wall;

        std::vector<Rect> rooms;
        std::uniform_int_distribution<> roomW(4, 8);
        std::uniform_int_distribution<> roomH(4, 6);
        std::uniform_int_distribution<> roomX(1, width - 10);
        std::uniform_int_distribution<> roomY(1, height - 10);

        int attempts = 0;
        while (rooms.size() < maxRooms && attempts < 100) {
            attempts++;
            Rect r(roomX(rng), roomY(rng), roomW(rng), roomH(rng));

            // Check overlap
            bool overlaps = false;
            for (const auto& other : rooms) {
                if (r.intersects(other)) { overlaps = true; break; }
            }
            if (!overlaps) {
                carveRoom(level, r);
                if (!rooms.empty()) {
                    carveCorridor(level, rooms.back(), r);
                }
                rooms.push_back(r);
            }
        }

        findSpawnPoints(level);
        return level;
    }

    // Perlin-based terrain generation
    LevelData generateTerrain(int width, int height, float scale = 0.05f) {
        LevelData level;
        level.width = width;
        level.height = height;
        level.tiles.resize(width * height);

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                float n = noise.octaveNoise(x * scale, y * scale, 4, 0.5f);
                if (n < -0.3f) level.getTile(x, y).type = TileType::Hazard;
                else if (n < 0.0f) level.getTile(x, y).type = TileType::Empty;
                else if (n < 0.4f) level.getTile(x, y).type = TileType::Floor;
                else level.getTile(x, y).type = TileType::Wall;
            }
        }

        findSpawnPoints(level);
        return level;
    }

    void setSeed(unsigned int seed) {
        noise = PerlinNoise(seed);
        rng.seed(seed);
    }

private:
    PerlinNoise noise;
    std::mt19937 rng;

    LevelData smoothCave(const LevelData& input) {
        LevelData output = input;
        for (int y = 1; y < input.height - 1; y++) {
            for (int x = 1; x < input.width - 1; x++) {
                int walls = 0;
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        if (input.getTile(x + dx, y + dy).type == TileType::Wall) walls++;
                    }
                }
                output.getTile(x, y).type = walls > 4 ? TileType::Wall : TileType::Floor;
            }
        }
        return output;
    }

    void carveRoom(LevelData& level, const Rect& r) {
        for (int y = (int)r.y; y < (int)r.y + (int)r.h; y++) {
            for (int x = (int)r.x; x < (int)r.x + (int)r.w; x++) {
                level.getTile(x, y).type = TileType::Floor;
            }
        }
    }

    void carveCorridor(LevelData& level, const Rect& a, const Rect& b) {
        int x1 = (int)(a.x + a.w / 2), y1 = (int)(a.y + a.h / 2);
        int x2 = (int)(b.x + b.w / 2), y2 = (int)(b.y + b.h / 2);

        // Horizontal then vertical
        int x = std::min(x1, x2), endX = std::max(x1, x2);
        for (; x <= endX; x++) level.getTile(x, y1).type = TileType::Floor;

        int y = std::min(y1, y2), endY = std::max(y1, y2);
        for (; y <= endY; y++) level.getTile(x2, y).type = TileType::Floor;
    }

    void findSpawnPoints(LevelData& level) {
        for (int y = 1; y < level.height - 1; y++) {
            for (int x = 1; x < level.width - 1; x++) {
                if (level.getTile(x, y).type == TileType::Floor) {
                    if (level.playerSpawn.first == 0) {
                        level.playerSpawn = {x, y};
                    } else if (level.enemySpawns.size() < 10) {
                        level.enemySpawns.push_back({x, y});
                    }
                }
            }
        }
    }
};

} // namespace echo
