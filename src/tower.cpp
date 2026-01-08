#include "tower.hpp"

// =============================
// Implémentation de Tour (base)
// =============================

Tour::Tour(sf::Vector2f towerPosition)
    : position(towerPosition)
{
    shape.setSize(sf::Vector2f(size, size));
    shape.setOrigin(size / 2.f, size / 2.f);
    shape.setPosition(position);
    shape.setFillColor(color);
}

void Tour::update(float dt){
    timeSinceLastShot += dt;
}

bool Tour::canShoot() const {
    return timeSinceLastShot >= cooldown;
}

void Tour::resetCooldown(){
    timeSinceLastShot = 0.f;
}

void Tour::draw(sf::RenderWindow &window) const {
    window.draw(shape);
}

sf::Vector2f Tour::getCentre() const {
    // On considère que position = centre de la tour
    return position;
}


// =============================
// Implémentation des dérivées
// =============================

// Tour rapide
TourRapide::TourRapide(sf::Vector2f pos)
    : Tour(pos)
{
    power    = 5;                 // moins de dégâts
    range    = 150.f;             // portée plus faible
    cooldown = 0.3f;              // tire très vite
    color    = sf::Color::Yellow;
    shape.setFillColor(color);
}

// Tour sniper
TourSniper::TourSniper(sf::Vector2f pos)
    : Tour(pos)
{
    power    = 25;                // gros dégâts
    range    = 400.f;             // très grande portée
    cooldown = 2.0f;              // tire lentement
    color    = sf::Color::Magenta;
    shape.setFillColor(color);
}
