#include "projectile.hpp"
#include <cmath>
#include <algorithm>

// Constructeur mis à jour avec weak_ptr
Projectile::Projectile(sf::Vector2f start, std::weak_ptr<Enemy> targetEnemy, Tour* source, float speed_): 
    projectilePos(start),
    target(targetEnemy), // Ça marche maintenant car les types correspondent
    sourceTower(source),
    speed(speed_)
{
    shape.setRadius(radius);
    shape.setOrigin(radius, radius); // setOrigin prend 2 floats, pas {x,y}
    shape.setFillColor(projectilColor);
    shape.setPosition(projectilePos);
}

void Projectile::update(float dt) {
    // 1. On essaie de verrouiller la cible (transformer weak_ptr en shared_ptr)
    auto enemyPtr = target.lock();

    // 2. Si enemyPtr est null (ennemi supprimé) ou marqué détruit
    if (!enemyPtr || enemyPtr->isDestroyed()) {
        destroyed = true;
        return;
    }   

    // 3. Sinon, on peut utiliser enemyPtr comme un pointeur normal
    sf::Vector2f enemyPos = enemyPtr->getPosition();

    sf::Vector2f dir = normalize(enemyPos - projectilePos);
    projectilePos += dir * speed * dt;
    shape.setPosition(projectilePos);
}

void Projectile::draw(sf::RenderTarget& target) const {
    target.draw(shape);
}

bool Projectile::isOffscreen(const sf::RenderWindow& window) const {
    auto size = window.getSize(); // getSize renvoie un Vector2u
    return projectilePos.x < 0.f || projectilePos.y < 0.f ||
           projectilePos.x > static_cast<float>(size.x) ||
           projectilePos.y > static_cast<float>(size.y);
}

bool Projectile::collidesWith() const {
    // On verrouille pour vérifier la collision
    if (auto enemyPtr = target.lock()) {
        sf::Vector2f enemyPos = enemyPtr->getPosition();
        float enemyRadius = enemyPtr->getRadius();
        float dist = std::hypot(projectilePos.x - enemyPos.x, projectilePos.y - enemyPos.y);
        return dist < (radius + enemyRadius);
    }
    return false; // Si l'ennemi n'existe plus, pas de collision
}

sf::Vector2f Projectile::normalize(const sf::Vector2f& v) {
    float len = std::hypot(v.x, v.y);
    return len == 0.f ? sf::Vector2f(0.f, 0.f) : v / len;
}