#include "enemy.hpp"
#include "map.hpp" // Pour TILE_SIZE si besoin
#include <random>
#include <cmath>

// =============================
// Implémentation de Enemy (base)
// =============================

Enemy::Enemy(float hp, float spd, float bDamage, const std::vector<sf::Vector2f>& startPositions, sf::Color c)
    : maxHealth(hp), currentHealth(hp), speed(spd), baseDamage(bDamage), color(c)
{
    // Sélection aléatoire de la position de départ
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
    if (!startPositions.empty()) {
        std::uniform_int_distribution<> dis(0, startPositions.size() - 1);
        int index = dis(gen);
        startPosition = startPositions[index];
        position = startPositions[index];
    }
}

void Enemy::takeDamages(int damages){
    currentHealth -= damages;
    if (currentHealth <= 0) destroyed = true;
}

void Enemy::setPath(const std::vector<std::pair<int, int>>& newPath){
    path = newPath;
    pathIndex = 0;
}

void Enemy::update(float dt) { // N'oubliez pas le dt ici
    // On s'assure qu'on a un chemin
    if (path.empty()) return;

    if (pathIndex < path.size()) {
        // 1. Calcul de la cible
        sf::Vector2f target(
            path[pathIndex].first * TILE_SIZE + TILE_SIZE / 2.f,
            path[pathIndex].second * TILE_SIZE + TILE_SIZE / 2.f
        );

        // 2. Calcul du vecteur direction et de la distance restante
        sf::Vector2f dir = target - position;
        float distanceRestante = std::hypot(dir.x, dir.y); // hypot = sqrt(x*x + y*y)

        // 3. Calcul de la distance qu'on VEUT parcourir ce tour-ci
        float distanceAParcourir = speed * dt;

        // 4. LA CORRECTION MAGIQUE :
        // Si on va aller plus loin que la cible, on s'arrête pile dessus !
        if (distanceRestante <= distanceAParcourir) {
            position = target; // On se téléporte pile sur le point (snap)
            pathIndex++;       // On valide la case suivante
        } 
        else {
            // Sinon, on avance normalement
            dir /= distanceRestante; // Normalisation
            position += dir * distanceAParcourir;
        }
    } 
    else {
        reachedGoal = true;
    }
}

// void Enemy::update(float dt) {
//     if (path.empty()) return;

//     if (pathIndex < path.size()) {
//         // Cible actuelle (centre de la case)
//         sf::Vector2f target(
//             path[pathIndex].first * TILE_SIZE + TILE_SIZE / 2.f,
//             path[pathIndex].second * TILE_SIZE + TILE_SIZE / 2.f
//         );

//         sf::Vector2f dir = target - position;
//         float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);

//         if (length > speed) { 
//             // On avance vers la cible
//             dir /= length;     
//             position += dir * speed * dt; 
//         } else {
//             // On est arrivé sur la case (ou on l'a dépassée avec la vitesse)
//             position = target; 
//             pathIndex++;
//         }
//     } else {
//         // Fin du chemin atteinte
//         reachedGoal = true;
//     }
// }

void Enemy::draw(sf::RenderWindow &window){
    sf::CircleShape circle(radius);
    circle.setFillColor(color); // Utilise la couleur spécifique du monstre
    circle.setOrigin(radius, radius);
    circle.setPosition(position);
    window.draw(circle);

    // --- Barre de vie ---
    float barWidth  = radius * 2.f;
    float barHeight = 4.f;
    float HpRatio   = currentHealth / maxHealth;
    if (HpRatio < 0) HpRatio = 0;

    // Fond rouge
    sf::RectangleShape backBar(sf::Vector2f(barWidth, barHeight));
    backBar.setFillColor(sf::Color::Red);
    backBar.setOrigin(barWidth / 2.f, barHeight / 2.f);
    backBar.setPosition(position.x, position.y - radius - 6.f);
    window.draw(backBar);

    // Barre verte
    sf::RectangleShape lifeBar(sf::Vector2f(barWidth * HpRatio, barHeight));
    lifeBar.setFillColor(sf::Color::Green);
    lifeBar.setOrigin((barWidth * HpRatio) / 2.f, barHeight / 2.f);
    // Astuce d'affichage : aligner à gauche pour que ça réduise proprement
    // (Ici votre méthode avec Origin centré marche si on recalcule le centre, 
    // mais aligner à gauche est souvent plus simple. Gardons votre logique pour l'instant).
    lifeBar.setPosition(position.x - (barWidth - (barWidth * HpRatio))/2.f , position.y - radius - 6.f); 
    // Correction position lifeBar : pour faire simple, dessinez le vert par dessus le rouge, aligné à gauche :
    lifeBar.setOrigin(0, barHeight / 2.f); 
    lifeBar.setPosition(position.x - radius, position.y - radius - 6.f);

    window.draw(lifeBar);
}

// =============================
// Implémentation des classes dérivées
// =============================

// Goblin : PV=30, Vitesse=2.0 (Rapide), Dégâts=1, Couleur=Vert Clair
Goblin::Goblin(const std::vector<sf::Vector2f>& startPositions)
    : Enemy(30.f, 50.f, 1.f, startPositions, sf::Color(100, 255, 100)) 
{
    radius = 8.f; // Plus petit
}

// Géant : PV=150, Vitesse=0.8 (Lent), Dégâts=5, Couleur=Gris Foncé
Geant::Geant(const std::vector<sf::Vector2f>& startPositions)
    : Enemy(150.f, 40.f, 5.f, startPositions, sf::Color(100, 100, 100)) 
{
    radius = 14.f; // Plus gros
}

// Bomber : PV=10, Vitesse=3.0 (Très Rapide), Dégâts=10, Couleur=Rouge Vif
Bomber::Bomber(const std::vector<sf::Vector2f>& startPositions)
    : Enemy(10.f, 70.f, 10.f, startPositions, sf::Color(255, 50, 50)) 
{
    radius = 7.f; // Petit
}