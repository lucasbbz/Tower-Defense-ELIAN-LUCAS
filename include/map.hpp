#ifndef MAP_HPP
#define MAP_HPP

#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>

#include "tower.hpp"
#include "enemy.hpp"
#include "projectile.hpp"

constexpr int MAP_WIDTH  = 30;
constexpr int MAP_HEIGHT = 30;
constexpr int TILE_SIZE  = 24;

class Map {
public:
    Map();
    std::vector<sf::Vector2f> getStartPositions() const;
    std::vector<sf::Vector2f> getGoalPositions() const;
    int getCoins() const {return coins;}; 
    // Ressource disponible pour acheter ou améliorer des tours
    // On laisse le destructeur par défaut
    ~Map() = default;

    // Empêche la copie (à cause des unique_ptr)
    Map(const Map&) = delete;
    Map& operator=(const Map&) = delete;

    // Autorise le move (déplacement)
    Map(Map&&) = default;
    Map& operator=(Map&&) = default;

    void createEnemy();
    void createTower(sf::Vector2f mousePosition);
    void update(float dt, sf::RenderWindow& window);
    void draw(sf::RenderWindow &window);

    float getLives() const {return lives;};

    void restart();

private:
    int tileMap[MAP_HEIGHT][MAP_WIDTH];
    std::vector<std::shared_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<Tour>> towers;
    std::vector<Projectile> projectiles;

    sf::RectangleShape tile;
    sf::Texture mapTexture;
    sf::Sprite mapSprite;
    sf::Image mapImage;
    sf::Font font;
   

    sf::Texture coeurTexture;
    sf::Sprite coeurSprite;
    sf::RectangleShape vieEnMoins;
    // Nombre de vie du joueur
    float maxLives = 10;
    float lives;
    float pourcentageDeVie;

    int coins = 0;

};

#endif
