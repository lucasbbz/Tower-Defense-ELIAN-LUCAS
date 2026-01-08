#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include <SFML/Graphics.hpp>
#include "map.hpp"
#include "clock.hpp"

// Définition des états du jeu
enum GameState {
    MENU_START,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class Simulation {
public:
    Simulation();
    void run();

private:
    // Méthodes utilitaires
    void resetGame();     // Pour recommencer la partie
    void handleInput(sf::RenderWindow& window, sf::Event& event);
    void renderUI(sf::RenderWindow& window); // Pour dessiner les textes des menus

    // Variables membres
    GameState currentState;
    sf::Font font;
    Map map; 
    
    // Timer pour le spawn (déplacé ici pour être reset aussi)
    Clock enemyClock;
    sf::Clock frameClock;

    // Image pour les menu démarrer et pause
    sf::Texture menuDemarrerTexture; 
    sf::Sprite menuDemarrerSprite;
    sf::Texture menuPauseTexture;
    sf::Sprite menuPauseSprite;
    sf::Texture menuGameOverTexture;
    sf::Sprite menuGameOverSprite;



};

#endif