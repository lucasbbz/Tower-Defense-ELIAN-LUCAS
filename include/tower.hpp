#ifndef TOWER_HPP
#define TOWER_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>

// =============================
// Classe de base : Tour
// =============================
class Tour {
protected:
    sf::Vector2f position;
    sf::RectangleShape shape;
    float size = 25.f;                    // côté du carré en pixels
    sf::Color color = sf::Color::Cyan;
    int   power    = 10;                  // dégâts
    float range    = 200.f;               // portée en pixels
    float cooldown = 1.0f;                // temps entre 2 tirs en secondes
    float timeSinceLastShot = 0.f;        // temps depuis le dernier tir

public:
    // Constructeur
    Tour(sf::Vector2f towerPosition);

    // Destructeur virtuel -> indispensable pour l’héritage polymorphe
    virtual ~Tour() = default;

    // Mise à jour : gère le cooldown
    virtual void update(float dt);

    // La tour peut-elle tirer ?
    virtual bool canShoot() const;

    // Reset du cooldown après un tir
    virtual void resetCooldown();

    // Accesseurs
    virtual int   getPower() const  { return power; }
    virtual float getRange() const  { return range; }

    // Centre de la tour (utile pour la distance / position du projectile)
    sf::Vector2f getCentre() const;

    // Dessin
    virtual void draw(sf::RenderWindow &window) const;
};


// =============================
// Classes dérivées de Tour
// =============================

// Tour basique : stats par défaut (comme ton ancienne tour)
class TourBasique : public Tour {
public:
    using Tour::Tour; // réutilise le constructeur Tour(sf::Vector2f)
};

// Tour rapide : faible dégâts, faible portée, mais cadence élevée
class TourRapide : public Tour {
public:
    TourRapide(sf::Vector2f pos);
};

// Tour sniper : gros dégâts, très grande portée, mais cadence lente
class TourSniper : public Tour {
public:
    TourSniper(sf::Vector2f pos);
};

#endif // TOWER_HPP
