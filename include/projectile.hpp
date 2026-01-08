#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "enemy.hpp"
#include "tower.hpp"

// Classe représentant un projectile tiré par une tour
class Projectile {
public:
    // Constructeur : crée un projectile allant de 'start' vers 'target' à une certaine vitesse
    Projectile(sf::Vector2f start, std::weak_ptr<Enemy> targetEnemy, Tour* source, float speed_);

    // Met à jour la position du projectile selon le temps écoulé (dt)
    void update(float dt);

    // Ces deux méthodes servent pour pouvoir détruire le projectile proprement dans le vector de projectiles
    // Elles se servent de la variable bool destroyed
    // La première marque les projectiles à supprimer en passant cette variable à true
    // La seconde transmet l'information de cette variable
    void markForDestruction(){destroyed = true;};
    bool isDestroyed() const {return destroyed;};

    // Dessine le projectile dans la fenêtre cible
    void draw(sf::RenderTarget& target) const;

    // Indique si le projectile est sorti de la fenêtre
    bool isOffscreen(const sf::RenderWindow& w) const;

    // Vérifie s'il touche un ennemi
    bool collidesWith() const;

    // Accesseur de position
    sf::Vector2f getPosition() const { return projectilePos; }

    std::shared_ptr<Enemy> getTarget() const { return target.lock(); }

    Tour* getTower() const {return sourceTower;}

    // Destructeur
    virtual ~Projectile(){}

private:
    // Méthode utilitaire pour normaliser un vecteur
    static sf::Vector2f normalize(const sf::Vector2f& v);

    // On met attribut l'enemy que le projectile doit suivre
    std::weak_ptr<Enemy> target;

    // On met en attribut la tour qui a tiré le projectile
    Tour* sourceTower = nullptr;


    sf::Vector2f projectilePos;
    float radius = 8.f;
    sf::Color projectilColor = sf::Color::Green;
    sf::CircleShape shape;
    float speed;
    bool destroyed = false;
};