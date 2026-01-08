#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

// =============================
// Classe de base : Enemy
// =============================
class Enemy {
protected:
    float maxHealth;
    float currentHealth;
    float speed;
    float baseDamage;
    sf::Color color; // Ajout d'une couleur spécifique par type

    bool destroyed = false;
    bool reachedGoal = false;

    sf::Vector2f position;
    sf::Vector2f startPosition;
    float radius = 10.f;

    std::vector<std::pair<int, int>> path;
    size_t pathIndex = 0; // size_t est mieux que int pour les index de vecteur

public:
    // Constructeur de base
    Enemy(float hp, float spd, float bDamage, const std::vector<sf::Vector2f>& startPositions, sf::Color c);

    virtual ~Enemy() = default;

    // Méthodes inchangées
    void takeDamages(int damages);
    void update(float dt);
    void draw(sf::RenderWindow &window); // Plus besoin de passer la couleur, elle est interne

    // Accesseurs / Mutateurs
    sf::Vector2f getPosition() const { return position; }
    sf::Vector2f getStartPosition() const { return startPosition; }
    float getRadius() const { return radius; }
    bool isDestroyed() const { return destroyed; }
    bool hasReachedGoal() const { return reachedGoal; }
    
    void setPath(const std::vector<std::pair<int, int>>& newPath);
};

// =============================
// Classes dérivées d'ennemis
// =============================

// Goblin : Rapide, peu de vie, dégâts moyens
class Goblin : public Enemy {
public:
    Goblin(const std::vector<sf::Vector2f>& startPositions);
};

// Géant : Lent, énormément de vie, gros dégâts
class Geant : public Enemy {
public:
    Geant(const std::vector<sf::Vector2f>& startPositions);
};

// Bomber (ou Runner) : Très rapide, très fragile, explose (gros dégâts)
class Bomber : public Enemy {
public:
    Bomber(const std::vector<sf::Vector2f>& startPositions);
};

#endif