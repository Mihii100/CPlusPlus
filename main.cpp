#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <memory>
#include <algorithm>

// Simple 2D Vector class for positions and movement
class Vec2 {
public:
    float x, y;
    
    Vec2(float x = 0, float y = 0) : x(x), y(y) {}
    
    Vec2 operator+(const Vec2& other) const {
        return Vec2(x + other.x, y + other.y);
    }
    
    Vec2 operator*(float scalar) const {
        return Vec2(x * scalar, y * scalar);
    }
    
    float distance(const Vec2& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// Base GameObject class - all game objects inherit from this
class GameObject {
public:
    Vec2 position;
    Vec2 velocity;
    std::string name;
    bool active;
    
    GameObject(const std::string& name, Vec2 pos) 
        : position(pos), velocity(0, 0), name(name), active(true) {}
    
    virtual ~GameObject() {}
    
    virtual void update(float deltaTime) {
        // Update position based on velocity
        position = position + velocity * deltaTime;
    }
    
    virtual void render() {
        std::cout << name << " at (" << position.x << ", " << position.y << ")\n";
    }
    
    virtual bool checkCollision(const GameObject& other, float radius = 1.0f) {
        return position.distance(other.position) < radius;
    }
};

// Player class - represents the player character
class Player : public GameObject {
public:
    int health;
    int score;
    
    Player(Vec2 pos) : GameObject("Player", pos), health(100), score(0) {}
    
    void move(float dx, float dy) {
        velocity.x = dx;
        velocity.y = dy;
    }
    
    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }
    
    void addScore(int points) {
        score += points;
    }
    
    void render() override {
        std::cout << "Player at (" << position.x << ", " << position.y 
                  << ") | Health: " << health << " | Score: " << score << "\n";
    }
};

// Enemy class - represents enemy objects
class Enemy : public GameObject {
public:
    int damage;
    
    Enemy(Vec2 pos, int dmg) : GameObject("Enemy", pos), damage(dmg) {}
    
    void chaseTarget(const Vec2& target, float speed) {
        Vec2 direction(target.x - position.x, target.y - position.y);
        float dist = position.distance(target);
        if (dist > 0) {
            velocity.x = (direction.x / dist) * speed;
            velocity.y = (direction.y / dist) * speed;
        }
    }
};

// Game Engine class - manages the entire game
class GameEngine {
private:
    std::vector<std::shared_ptr<GameObject>> gameObjects;
    std::unique_ptr<Player> player;
    bool running;
    float deltaTime;
    int frameCount;
    
public:
    GameEngine() : running(false), deltaTime(0.016f), frameCount(0) {
        player = std::make_unique<Player>(Vec2(50, 50));
    }
    
    void addGameObject(std::shared_ptr<GameObject> obj) {
        gameObjects.push_back(obj);
    }
    
    Player* getPlayer() {
        return player.get();
    }
    
    void start() {
        running = true;
        std::cout << "=== Game Engine Started ===\n";
    }
    
    void update() {
        if (!running) return;
        
        frameCount++;
        
        // Update player
        player->update(deltaTime);
        
        // Update all game objects
        for (auto& obj : gameObjects) {
            if (obj->active) {
                obj->update(deltaTime);
                
                // Check collision with player
                if (obj->checkCollision(*player, 2.0f)) {
                    std::cout << "Collision detected with " << obj->name << "!\n";
                }
            }
        }
        
        // Remove inactive objects
        gameObjects.erase(
            std::remove_if(gameObjects.begin(), gameObjects.end(),
                [](const std::shared_ptr<GameObject>& obj) { return !obj->active; }),
            gameObjects.end()
        );
    }
    
    void render() {
        if (!running) return;
        
        std::cout << "\n--- Frame " << frameCount << " ---\n";
        player->render();
        
        for (auto& obj : gameObjects) {
            if (obj->active) {
                obj->render();
            }
        }
    }
    
    void stop() {
        running = false;
        std::cout << "\n=== Game Engine Stopped ===\n";
    }
    
    bool isRunning() const {
        return running;
    }
};

// Example usage
int main() {
    // Create game engine
    GameEngine engine;
    
    // Get player and set initial velocity
    Player* player = engine.getPlayer();
    player->move(5.0f, 3.0f);
    
    // Add some enemies
    auto enemy1 = std::make_shared<Enemy>(Vec2(10, 10), 10);
    auto enemy2 = std::make_shared<Enemy>(Vec2(80, 80), 15);
    
    engine.addGameObject(enemy1);
    engine.addGameObject(enemy2);
    
    // Start the engine
    engine.start();
    
    // Simulate 5 frames
    for (int i = 0; i < 5; i++) {
        engine.update();
        engine.render();
        
        // Make enemies chase player
        enemy1->chaseTarget(player->position, 2.0f);
        enemy2->chaseTarget(player->position, 1.5f);
    }
    
    // Stop the engine
    engine.stop();
    
    std::cout << "\nFinal player stats:\n";
    std::cout << "Position: (" << player->position.x << ", " << player->position.y << ")\n";
    std::cout << "Health: " << player->health << "\n";
    std::cout << "Score: " << player->score << "\n";
    
    return 0;
}