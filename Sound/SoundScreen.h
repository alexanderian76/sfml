#pragma once

#include "../Menu/Screen.h"
#include "../GlobalObjects.h"
#include <SFML/Audio.hpp>
#include "../utils/utils.h"
#include "../consts.h"

class SoundScreen : public Screen
{
private:
    Sound *sound = nullptr;
    SoundBuffer buffer;

public:
    SoundScreen()
    {
        this->id = (int)ScreenId::SOUND;
        this->screenType = 4;
        std::cout << "HELLO " << GlobalObjects::screenManager->currentScreenId() << std::endl;
        if (GlobalObjects::screenManager->findScreenById((int)ScreenId::GAME) != nullptr)
        {

            if(!buffer.loadFromFile(getResourcePath() + "test.wav"))
                std::cout << "Fail to load sound" << std::endl;
            else
            {
                sound = new Sound(buffer);
                sound->setVolume(GlobalObjects::settings->isMute ? 0.f : 100.f);
                sound->play();
            }
        }
    }
    ~SoundScreen() override
    {
        try
        {
            if (sound != nullptr)
            {
                delete sound;
                sound = nullptr;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    void update(sf::Time deltaTime) override
    {
        try
        {
            if (sound != nullptr)
            {
                if (sound->getStatus() == Sound::Status::Stopped)
                {
                    // Звук закончился, удаляем экран
                   // GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::SOUND));
                   sound->play();
                }
            }
            else
            {
                // Звук не загрузился, удаляем экран
                GlobalObjects::screenManager->removeScreen(static_cast<int>(ScreenId::SOUND));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    void onEnter() override
    {
        std::cout << "Enter Sound screeen" << std::endl;
    }
    void onEntered() override
    {
        std::cout << "Entered Sound screeen" << std::endl;
    }
    void onExit() override
    {
    }

    void handleInput(const sf::Event &event, sf::RenderWindow &window) override
    {
        try
        {
            if (event.is<sf::Event::KeyPressed>())
            {
                const auto *pressedKey = event.getIf<sf::Event::KeyPressed>();
                if (pressedKey->scancode == sf::Keyboard::Scancode::M)
                {
                    GlobalObjects::settings->isMute = !GlobalObjects::settings->isMute;
                    sound->setVolume(GlobalObjects::settings->isMute ? 0.f : 100.f);
                }
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    void draw(sf::RenderWindow &window) override
    {
    }
};