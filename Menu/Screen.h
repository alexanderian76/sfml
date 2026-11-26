// Screen.hpp
#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <memory>
#include <stack>
#include <iostream>
#include <vector>

// Базовый класс для всех экранов (меню, игра, настройки)
class Screen
{
public:
    virtual ~Screen() { std::cout << "SCREEN ~~~~~" << std::endl; };
    virtual void handleInput(const sf::Event &event, sf::RenderWindow &window) {};
    virtual void update(sf::Time deltaTime) {};
    virtual void draw(sf::RenderWindow &window) {};
    virtual void onEnter() {}
    virtual void onEntered() {}
    virtual void onExit() {}
    int screenType = 0;
    int id = 0;
    bool isWindowActive = true;
};

// Менеджер экранов
class ScreenManager
{
private:
    std::vector<Screen *> screens;
    std::vector<Screen *> toRemove;
    std::vector<Screen *> toPush;

    void flushRemovals()
    {
        for (Screen *s : toRemove)
        {
            std::erase_if(screens, [s](const Screen *sc)
                              { return sc->id == s->id; });
        }
        for (Screen *s : toRemove)
        {
            if (s)
            {
                s->onExit();
                delete s;
            }
        }
        
        toRemove.clear();
    }
    void flushPush()
    {
        for (Screen *s : toPush)
        {
            if (findScreenById(s->id) != nullptr)
        {
            continue;
        }
            s->onEnter();
            screens.push_back(std::move(s));
            this->screens.back()->onEntered();
        }
        
        toPush.clear();
    }

public:
    void pushScreen(Screen *screen)
    {
        std::cout << "PUSH_SCREEN: " << screen->id << std::endl;
        int id = screen->id;
        if (findScreenById(id) != nullptr)
        {
           // delete screen;
          //  return;
        }

        //screen->onEnter();
      //  screens.push_back(std::move(screen));
      //  this->screens.back()->onEntered();
      toPush.push_back(std::move(screen));
       /* for (Screen *s : screens)
        {
         std::cout << "SCREEN: " << s->id << std::endl;
        }*/
    }

    int currentScreenType()
    {
        if (!screens.empty())
            return screens.back()->screenType;
        return -1;
    }

    int currentScreenId()
    {
        if (!screens.empty())
            return screens.back()->id;
        return -1;
    }

    Screen *findScreenById(int id)
    {
        for (Screen *s : screens)
        {
            if (s && s->id == id)
                return s;
        }
        return nullptr;
    }

    void removeScreen(int id)
    {
        Screen *target = findScreenById(id);
        if (target)
        {
             toRemove.push_back(std::move(target));
            std::cout << "Remove screen: " << target->id <<std::endl;
          //  screens.remove(target);
         /* std::erase_if(screens, [id](const Screen *s)
                              { return s->id == id; });

                              target->onExit();
            delete target;*/
            
            std::cout << "Removed screen" << target->id <<std::endl;
            
        }
    }

    void handleInput(const sf::Event &event, sf::RenderWindow &window)
    {
     //   std::cout << "SCREEN HANDLE " << std::endl;
        if (screens.empty())
            return;
        int length = screens.size();
//if(event.getIf<sf::Event::KeyPressed>() != nullptr)
       // std::cout << "SCREEN HANDLE 3" << (int)(event.getIf<sf::Event::KeyPressed>()->code) << std::endl;
        for (int i = 0; i < length; i++)
        {
            if ( screens[i] && screens[i]->isWindowActive)
            {
                screens[i]->handleInput(event, window);
            }
        }

      /*  for (auto *s : screens)
        {
            if (s && !s->isWindowActive)
            {
                //s->handleInput(event, window);
            }
        }*/
     //   flushRemovals();
    }

    void update(sf::Time deltaTime)
    {
//std::cout << "SCREEN UPDATE " << std::endl;
        if (screens.empty())
            return;
        int length = screens.size();
        for (int i = 0; i < length; i++)
        {
            if ( screens[i] && screens[i]->isWindowActive)
            {
                screens[i]->update(deltaTime);
            }
        }
/*
        for (auto *s : screens)
        {
            if (s && s->isWindowActive)
            {
                s->update(deltaTime);
            }
        }*/
      /*  for (auto *s : screens)
        {
            if (s && !s->isWindowActive)
            {
              //  s->update(deltaTime);
            }
        }*/

      //  flushRemovals();
    }

    void draw(sf::RenderWindow &window)
    {
      //  std::cout << "SCREEN DRAW " << std::endl;
        if (screens.empty())
            return;

        int length = screens.size();
        for (int i = 0; i < length; i++)
        {
            if ( screens[i] && screens[i]->isWindowActive)
            {
                screens[i]->draw(window);
            }
        }
/*
        for (auto *s : screens)
        {
            if (s && !s->isWindowActive)
            {
               // s->draw(window);
            }
        }

        window.setView(window.getDefaultView());

        for (auto *s : screens)
        {
            if (s && s->isWindowActive)
            {
                s->draw(window);
            }
        }
        flushRemovals();*/
    }

    bool isEmpty() const
    {
        return screens.empty();
    }

    void prepareScreens()
    {
        flushRemovals();
        flushPush();
    }

    ~ScreenManager()
    {
        std::cout << "Delete ScreenManager" << std::endl;
        for (Screen *s : screens)
            delete s;
        screens.clear();
       // toRemove.clear();
    }
};
