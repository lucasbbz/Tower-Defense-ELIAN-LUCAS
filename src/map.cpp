#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "enemy.hpp"
#include "map.hpp"
#include "Astar.hpp"

Map::Map() : lives(maxLives), coins(100)
{
    sf::Image img;
    if (!img.loadFromFile("../levels/level_1.png"))
        throw std::runtime_error("Impossible de charger la map !");

    // Vérification des dimensions
    if (img.getSize().x != MAP_WIDTH || img.getSize().y != MAP_HEIGHT)
        throw std::runtime_error("Dimensions de l'image incorrectes !");

    // Lecture pixel par pixel
    for (unsigned y = 0; y < MAP_HEIGHT; ++y) {
        for (unsigned x = 0; x < MAP_WIDTH; ++x) {

            sf::Color c = img.getPixel(x, y);

            if (c == sf::Color::White)            // décors
                tileMap[y][x] = 0;         
            else if (c == sf::Color::Black)       // case pour les chemins
                tileMap[y][x] = 1;         
            else if (c == sf::Color::Green)       // départ
                tileMap[y][x] = 2;         
            else if (c == sf::Color::Red)         // arrivée
                tileMap[y][x] = 3;         
            else if (c == sf::Color::Blue)        // Zone pour les tours
                tileMap[y][x] = 4;         
            else if (c == sf::Color(128,128,128)) // Zone milieu de map, toujours pas d'utilité définie
                tileMap[y][x] = 5;         
            else tileMap[y][x] = 0;

        }
    }

    tile.setSize(sf::Vector2f(TILE_SIZE, TILE_SIZE));


    if (!font.loadFromFile("../assets/ka1.ttf")) {
        std::cerr << "Erreur : impossible de charger la police !" << std::endl;
        // Fallback si la police ne charge pas pour éviter le crash
        // (optionnel mais recommandé)
    }

    // Chargement de l'image des coeurs qui représente la vie du joueur  
    if (!coeurTexture.loadFromFile("../assets/coeur.png")) {
        std::cerr << "Erreur : impossible de charger l'image du menu pause !" << std::endl;
    }
    coeurSprite.setTexture(coeurTexture);
    coeurSprite.setScale(0.08f, 0.08f);

}


std::vector<sf::Vector2f> Map::getStartPositions() const {
    std::vector<sf::Vector2f> starts;

    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            if (tileMap[y][x] == 2) { // case verte
                // On centre la position dans la case
                starts.emplace_back(x * TILE_SIZE + TILE_SIZE/2.f, y * TILE_SIZE + TILE_SIZE/2.f);
            }
        }
    }
    return starts;
}

std::vector<sf::Vector2f> Map::getGoalPositions() const {
    std::vector<sf::Vector2f> goals;

    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            if (tileMap[y][x] == 3) { // case verte
                // On centre la position dans la case
                goals.emplace_back(x * TILE_SIZE + TILE_SIZE/2.f, y * TILE_SIZE + TILE_SIZE/2.f);
            }
        }
    }
    return goals;
}

// Méthode pour recommencer une partie, on supprime tous les ennemis, tous les projectiles et toutes les tours
// On remet les compteurs de vie et d'argent à leur valeur de départ
void Map::restart(){
    lives = maxLives;
    coins = 100;

    enemies.clear();
    projectiles.clear();
    towers.clear();
}




void Map::createEnemy() {
    const std::vector<sf::Vector2f>& startPositions = getStartPositions();
    const std::vector<sf::Vector2f>& goalPositions = getGoalPositions();

    //Enemy enemy(60, 0.15, 3, startPositions);

    // CHOIX ALÉATOIRE DU TYPE D'ENNEMI
    // 0 = Goblin (60%), 1 = Geant (10%), 2 = Bomber (30%)
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> typeDis(0, 9);
    int randVal = typeDis(gen);
    std::shared_ptr<Enemy> enemy;

    if (randVal < 6) {
        enemy = std::make_shared<Goblin>(startPositions);
    } else if (randVal < 9) {
        enemy = std::make_shared<Bomber>(startPositions);
    } else {
        enemy = std::make_shared<Geant>(startPositions);
    }


    // Conversion pixel -> tile
    sf::Vector2f startPos = enemy->getStartPosition();
    std::pair<int,int> startTile(
        static_cast<int>(startPos.x / TILE_SIZE),
        static_cast<int>(startPos.y / TILE_SIZE)
    );

    // Choisir le chemin le plus court vers la case rouge atteignable
    std::vector<std::pair<int,int>> bestPath;
    size_t minLength = SIZE_MAX;

    for (const auto& goal : goalPositions) {
        std::pair<int,int> goalTile(
            static_cast<int>(goal.x / TILE_SIZE),
            static_cast<int>(goal.y / TILE_SIZE)
        );

        auto path = AStar(tileMap, startTile, goalTile);
        if (!path.empty() && path.size() < minLength) {
            minLength = path.size();
            bestPath = path;
        }
        
    }
    enemy->setPath(bestPath);
    enemies.push_back(std::move(enemy));
    
}



void Map::createTower(sf::Vector2f mousePosition){
    int tileX = static_cast<int>(mousePosition.x / TILE_SIZE);
    int tileY = static_cast<int>(mousePosition.y / TILE_SIZE);

    if (tileX < 0 || tileX >= MAP_WIDTH || tileY < 0 || tileY >= MAP_HEIGHT)
        return;

    // On vérifie qu'on est sur une case bleue (4) dédiée aux tours
    if (tileMap[tileY][tileX] != 4)
        return;

    sf::Vector2f towerPos(
        tileX * TILE_SIZE + TILE_SIZE / 2.f,
        tileY * TILE_SIZE + TILE_SIZE / 2.f
    );

    // Choix du type :
    //  1 : basique
    //  2 : rapide
    //  3 : sniper
    int type = 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        type = 2;
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
        type = 3;
    }

    std::unique_ptr<Tour> newTower;

    if (type == 1 && coins >= 30) {
        newTower = std::make_unique<TourBasique>(towerPos);
        towers.push_back(std::move(newTower));
        coins -= 30;
    } else if (type == 2 && coins >= 50) {
        newTower = std::make_unique<TourRapide>(towerPos);
        towers.push_back(std::move(newTower));
        coins -= 50;

    } else if(type == 3 && coins >= 60) {
        newTower = std::make_unique<TourSniper>(towerPos);
        towers.push_back(std::move(newTower));
        coins -= 60;
    }
    else {
        newTower = nullptr;
    }

    //towers.push_back(std::move(newTower));
}


// Met à jour la position des ennemies pour le moment mais c'est dans cette boucle qu'on va également mettre à jour les dégâts subis et supprimer les ennemies si besoin
void Map::update(float dt, sf::RenderWindow& window) {

    // Boucle for pour aller récupérer tous les objets ennemies créés dans le vecteur "enemies"
    for(auto &enemy : enemies) {
        // On déplace les ennemies à partir de la méthode move de la classe Enemy
        enemy->update(dt);
    }

    for (auto &towerPtr : towers) {
        towerPtr->update(dt);
    }

    // Pour chaque tour on regarde tous les ennemies pour savoir si ils sont dans la range de la tour
    // Si oui, la tour peut tirer, elle tire sur un seul ennemi à la fois, grâce au "break"
    // Il y a également un cooldown pour qu'elle ne tire pas en continu
    for (auto &towerPtr : towers) {
        for (auto &enemy : enemies) {
            sf::Vector2f towerPos = towerPtr->getCentre();
            sf::Vector2f enemyPos = enemy->getPosition();

            float distance = std::hypot(
                towerPos.x - enemyPos.x,
                towerPos.y - enemyPos.y
            );

            if (distance <= towerPtr->getRange()) {
                if (towerPtr->canShoot()) {
                    
                    projectiles.emplace_back(
                        towerPos,
                        enemy,
                        towerPtr.get(),   // Tour* (base)
                        400.f             // vitesse projectile
                    );
                    towerPtr->resetCooldown();
                }
                break; // une cible à la fois par tour
            }
        }
    }
    
    // On update la position de chaque projectile 
    // On vérifie s'ils remplissent une des conditions de suppression 
    // Si le projectile entre en collision avec un ennemi, il lui enlève des dégâts en fonction de la tour qui a tiré
    
    for(auto &projectile : projectiles){
        projectile.update(dt);

        if(projectile.collidesWith()){
            projectile.markForDestruction();
            if (auto ennemiTouche = projectile.getTarget()) {
                ennemiTouche->takeDamages(projectile.getTower()->getPower());
            }
        }
        else if (projectile.isOffscreen(window))
        {
            projectile.markForDestruction();
        }
    }

    // Supprime les projectiles détruits
    projectiles.erase(
    std::remove_if(projectiles.begin(), projectiles.end(),
                   [](const Projectile &p){ return p.isDestroyed(); }),
    projectiles.end());

    for (auto it = enemies.begin(); it != enemies.end(); ) {
        
        // Cas 1 : L'ennemi est mort (HP <= 0)
        if ((*it)->isDestroyed()) { // Supposons que isDestroyed() est true si PV <= 0
            coins += 10; // On gagne des sous !
            it = enemies.erase(it); // On supprime et on récupère le prochain itérateur
        }
        // Si l'ennemi atteint la base le joueur perd une vie
        else if ((*it)->hasReachedGoal()) {
            lives--; 
            it = enemies.erase(it);
        }
        else {
            ++it; // On passe à l'ennemi suivant
        }
    }
}

// On dessin la map et tous les objets à dessiner : les ennemies, les projectiles, et les tours
void Map::draw(sf::RenderWindow &window) {
    // La double boucle pour parcourir toute la matrice afin de dessiner les carreaux de la map en blanc ou en noir
    for(int y = 0; y < MAP_HEIGHT; ++y) {
        for(int x = 0; x < MAP_WIDTH; ++x) {
            tile.setPosition(x*TILE_SIZE, y*TILE_SIZE);
            if(tileMap[y][x] == 0)
                tile.setFillColor(sf::Color::White);
            else if (tileMap[y][x] == 1)
                tile.setFillColor(sf::Color::Black);
            else if (tileMap[y][x] == 2)
                tile.setFillColor(sf::Color::Green);
            else if (tileMap[y][x] == 3)
                tile.setFillColor(sf::Color::Red);
            else if (tileMap[y][x] == 4)
                tile.setFillColor(sf::Color::Blue);
            else if (tileMap[y][x] == 5)
                tile.setFillColor(sf::Color(128,128,128));

            window.draw(tile);
        }
    }


// 1. On dessine d'abord le coeur ENTIER en dessous
    coeurSprite.setPosition(710, 450);
    window.draw(coeurSprite);


    pourcentageDeVie = 160.f * ((maxLives - lives)/maxLives);
    vieEnMoins.setSize(sf::Vector2f(pourcentageDeVie, 160.f));
    vieEnMoins.setPosition(710, 450);
    vieEnMoins.setFillColor(sf::Color::Black);
    window.draw(vieEnMoins);

    sf::Text textLives;
    textLives.setFont(font); // Assure-toi d'avoir une font disponible
    textLives.setString("Lives : " + std::to_string((int)lives));
    textLives.setCharacterSize(20);
    textLives.setFillColor(sf::Color::White);
    textLives.setPosition(710, 650);
    window.draw(textLives);
    


    // On affiche le nombre de pièce que possède le joueur
    sf::Text textMoney;
    textMoney.setFont(font); // Assure-toi d'avoir une font disponible
    textMoney.setString("MONEY \n" + 
                        std::to_string(coins));
    textMoney.setCharacterSize(34);
    textMoney.setFillColor(sf::Color::White);
    textMoney.setPosition(710, 80);
    window.draw(textMoney);

    // On explique comment poser une tour
    sf::Text textPutTower;
    textPutTower.setFont(font); // Assure-toi d'avoir une font disponible
    textPutTower.setString("Clique simple   \n" 
                            "Tour basique\n");
    textPutTower.setCharacterSize(17);
    textPutTower.setFillColor(sf::Color::White);
    textPutTower.setPosition(710, 230);
    window.draw(textPutTower);

    // On affiche les touches pour créer les différents types de tour 
    sf::Text textTowerType;
    textTowerType.setFont(font); // Assure-toi d'avoir une font disponible
    textTowerType.setString("Press [A]   \n" 
                            "Tour rapide\n""\n" 
                            "Press [Z]  \n" 
                            "Tour de Sniper");
    textTowerType.setCharacterSize(17);
    textTowerType.setFillColor(sf::Color::White);
    textTowerType.setPosition(710, 320);
    window.draw(textTowerType);


    // Même boucle for pour parcourir tout le vecteur
    for(auto &enemy : enemies) {
        enemy->draw(window);
        // Pour le moment on applique ici la taille, la position et la couleur avant de dessiner les ennemies
        // mais on fera une méthode dans la classe Enemy pour une meilleure flexibilité
    }
    for (auto &towerPtr : towers) {
        towerPtr->draw(window);
    }

    for(auto &projectile : projectiles){
        projectile.draw(window);
    }
}



