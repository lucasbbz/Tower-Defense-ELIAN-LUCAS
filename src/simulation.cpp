#include "simulation.hpp"
#include <iostream>

// Constructeur : Initialisation des variables
Simulation::Simulation() : currentState(MENU_START), enemyClock(1.f) {
    // Chargement de la police (stockée maintenant dans la classe)
    if (!font.loadFromFile("../assets/ka1.ttf")) {
        std::cerr << "Erreur : impossible de charger la police !" << std::endl;
        // Fallback si la police ne charge pas pour éviter le crash
        // (optionnel mais recommandé)
    }

    // On vérifie que l'image est bien chargée et la met en texture
    if (!menuDemarrerTexture.loadFromFile("../assets/Menu_demarrer.png")) {
        std::cerr << "Erreur : impossible de charger l'image du menu démarrer!" << std::endl;
    }
    // On associe le sprite à la texture
    menuDemarrerSprite.setTexture(menuDemarrerTexture);
    menuDemarrerSprite.setScale(0.35f, 0.35f);
    
    if (!menuPauseTexture.loadFromFile("../assets/Menu_pause.png")) {
        std::cerr << "Erreur : impossible de charger l'image du menu pause !" << std::endl;
    }
    menuPauseSprite.setTexture(menuPauseTexture);
    menuPauseSprite.setScale(0.35f, 0.35f);

    if (!menuGameOverTexture.loadFromFile("../assets/Menu_GameOver.png")) {
        std::cerr << "Erreur : impossible de charger l'image du menu Game Over !" << std::endl;
    }
    menuGameOverSprite.setTexture(menuGameOverTexture);
    menuGameOverSprite.setScale(0.35f, 0.35f);

}

// Fonction pour remettre le jeu à zéro
void Simulation::resetGame() {
    //map = Map(); // On écrase l'ancienne map par une nouvelle toute neuve
    map.restart();
    enemyClock = Clock(1.f); // On reset le timer des ennemis
    frameClock.restart();
    std::cout << "Jeu redémarré !" << std::endl;
}

void Simulation::run() {
    sf::RenderWindow window(sf::VideoMode({900, 720}), "Tower Defense");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            
            // Gestion des entrées centralisée
            handleInput(window, event);
        }

        window.clear(); // On nettoie l'écran

        // --- LOGIQUE SELON L'ÉTAT ---
        
        if (currentState == MENU_START) {
            // Ici, on n'update pas la map, on affiche juste le menu
            renderUI(window);
        }
        else if (currentState == PLAYING) {
            // Calcul du Delta Time
            float dt = frameClock.restart().asSeconds();

            // Spawn des ennemis
            if (enemyClock.ready()) {
                map.createEnemy();
            }
        
            if (map.getLives() == 0){
                currentState = GAME_OVER;
            }

            // Mise à jour logique du jeu
            map.update(dt, window);
            
            // Dessin du jeu
            map.draw(window);
        }
        else if (currentState == PAUSED) {
            // En pause, on dessine le jeu (figé) en arrière-plan
            map.draw(window);
            // Et on dessine le menu pause par dessus
            renderUI(window);
            
            // Important : on restart l'horloge pour ne pas avoir un saut 
            // temporel énorme quand on reprend
            frameClock.restart(); 
        }
        else if (currentState == GAME_OVER){
            renderUI(window);
        }

        window.display();
    }
}

void Simulation::handleInput(sf::RenderWindow& window, sf::Event& event) {
    
    // Gestion des touches Clavier
    if (event.type == sf::Event::KeyPressed) {
        
        // Démarrer le jeu depuis le menu
        if (currentState == MENU_START && event.key.code == sf::Keyboard::Enter) {
            currentState = PLAYING;
            frameClock.restart();
        }

        // Mettre en pause ou reprendre (Touche Echap)
        if (event.key.code == sf::Keyboard::Escape) {
            if (currentState == PLAYING) {
                currentState = PAUSED;
            } else if (currentState == PAUSED) {
                currentState = PLAYING;
                frameClock.restart();
            }
        }

        // Recommencer la partie (Touche R) - Uniquement si on est en Pause ou perdu
        if (currentState == PAUSED && event.key.code == sf::Keyboard::R) {
            resetGame();
            currentState = PLAYING;
        }
        else if(currentState == PAUSED && event.key.code == sf::Keyboard::M){
            resetGame();
            currentState = MENU_START;
        }

        if(currentState == GAME_OVER && event.key.code == sf::Keyboard::R){
            resetGame();
            currentState = PLAYING;
        }
        else if (currentState == GAME_OVER && event.key.code == sf::Keyboard::M){
            resetGame();
            currentState = MENU_START;
        }
    }

    // Gestion de la Souris (Création de tour)
    // On autorise la création SEULEMENT si on joue
    if (currentState == PLAYING && event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
            sf::Vector2f localPosition(static_cast<float>(mousePixel.x),
                                       static_cast<float>(mousePixel.y));

            map.createTower(localPosition);
            
        }
    }
}

void Simulation::renderUI(sf::RenderWindow& window) {
    sf::Text text;
    text.setFont(font);
    text.setFillColor(sf::Color::White);
    text.setCharacterSize(20);

    if (currentState == MENU_START) {

        window.draw(menuDemarrerSprite);

    }
    else if (currentState == PAUSED) {

        window.draw(menuPauseSprite);

    }
    else if (currentState == GAME_OVER){
        window.draw(menuGameOverSprite);
    }
}