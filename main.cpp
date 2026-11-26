#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <stdio.h>
#include <string>
#include "PlayerController.h"
#include "./Enemy/EnemySpawner.h"

#include "./Menu/Menu.h"
#include "./Menu/Screen.h"
#include "./Menu/MainMenu.h"
#include "./Menu/GameScreen.h"

#include "GlobalObjects.h"
#include "Camera.h"
#include "Cutscene/Cutscene.h"
#include "utils/utils.h"
#include "consts.h"
#include "Levels/LevelManager.h"
#include "Levels/LevelSelectScreen.h"

// g++ main.cpp -lsfml-graphics -lsfml-network -lsfml-system -lsfml-window -lsfml-audio
using namespace sf;

int main()
{

    Font font;
    if (!font.openFromFile(getResourcePath() + "arialmt.ttf"))
    {
        throw std::runtime_error("Failed to load font");
    }

    SoundBuffer buffer;
    
    if(!buffer.loadFromFile(getResourcePath() + "test.wav")) {
        std::cout << "Fail to load test.wav" << std::endl;
    }

    auto video = sf::VideoMode::getDesktopMode();
    GlobalObjects::settings->resolution.y = video.size.y;
    GlobalObjects::settings->resolution.x = video.size.x;

    RenderWindow appWindow(video, "Bubble sort", State::Fullscreen);

    // Создаем камеру для мира 40000x40000
    GlobalObjects::camera = new Camera(appWindow, 40000.f, 40000.f);

    // Настройка камеры как в Hades
    GlobalObjects::camera->setFollowSpeed(4.5f);
    GlobalObjects::camera->setLookAheadFactor(0.4f);
    GlobalObjects::camera->setLookAheadMax(180.f);
    GlobalObjects::camera->setSoftBounds(sf::FloatRect({200.f, 200.f}, {3600.f, 3600.f}));

    appWindow.setMouseCursorVisible(false);
    std::cout << "HELLO" << std::endl;
    GlobalObjects::screenManager->pushScreen(new MainMenuScreen);
    
    // Add inventory screen to manager (stays hidden until needed)
    GlobalObjects::screenManager->pushScreen(new InventoryScreen);

    Clock clock;
    appWindow.setFramerateLimit(60);
    appWindow.clear(Color::Black);
    clock.start();

    appWindow.display();

    while (appWindow.isOpen())
    {
        if (GlobalObjects::screenManager != nullptr) {
            GlobalObjects::screenManager->prepareScreens();
        }
        // 1. Сначала обрабатываем события
        while (const auto event = appWindow.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                appWindow.close();
            }

            if (GlobalObjects::screenManager) {
                GlobalObjects::screenManager->handleInput(*event, appWindow);
            }
            if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                {
                    if (GlobalObjects::screenManager && !GlobalObjects::screenManager->isEmpty())
                    {
                        if (GlobalObjects::camera) {
                            GlobalObjects::camera->setZoom(1.f, 0.f);
                            GlobalObjects::camera->setViewDefault(appWindow);
                        }

                        if (GlobalObjects::screenManager->findScreenById((int)ScreenId::MAIN_MENU) != nullptr)
                        {
                            GlobalObjects::screenManager->removeScreen((int)ScreenId::MAIN_MENU);
                        }
                        else
                        {
                            GlobalObjects::screenManager->pushScreen(new MainMenuScreen);
                        }
                    }
                }
                else if (keyPressed->code == sf::Keyboard::Key::Z)
                {
                    if(GlobalObjects::screenManager && GlobalObjects::screenManager->findScreenById((int)ScreenId::CUTSCENE) == nullptr)
                        GlobalObjects::screenManager->pushScreen(new Cutscene("TestName", font, 36));
                }
            }
        }

        // 2. Обновляем логику
        Time deltaTime = clock.restart();
        if (GlobalObjects::screenManager != nullptr) {
            GlobalObjects::screenManager->update(deltaTime);
        }

        // 3. Очищаем и рисуем
        appWindow.clear(Color::Black);
        if (appWindow.getSize() != Vector2u(GlobalObjects::settings->resolution.x, GlobalObjects::settings->resolution.y))
            appWindow.setSize({GlobalObjects::settings->resolution.x, GlobalObjects::settings->resolution.y});
        if (GlobalObjects::screenManager) {
            GlobalObjects::screenManager->draw(appWindow);
        }
        appWindow.display();
        
    }

    // Cleanup
    delete GlobalObjects::screenManager;
    delete GlobalObjects::camera;
    delete GlobalObjects::settings;
    delete GlobalObjects::lootManager;

    return 0;
}

// Factory functions to resolve circular includes
Screen* createMainMenuScreen() {
    return new MainMenuScreen;
}

Screen* createGameScreen() {
    return new GameScreen;
}

Screen* createLevelSelectScreen() {
    return new LevelSelectScreen;
}
