/*
    Copyright (C) 2026  Luis Purizaca

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/ 

#pragma once 
#include <SFML/Graphics.hpp>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>

namespace GUI {

    class Txt : public sf::Drawable {
    public:
        Txt();
        bool loadFont(const std::string& fontPath);
        void setText(const std::string& str);
        void setCharacterSize(unsigned int size);
        void setPosition(float x, float y);
        void setRotationAngle(float RotationAngle);
        void setSize(unsigned int size);
        sf::Vector2f getBounds();
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    private:
        sf::Font font;
        sf::Text text; 
        bool fontLoaded = false;
    };

    class Btn : public sf::Drawable {
    public: 
        Btn();
        void setPosition(float x, float y);
        void setColorsOnOff(sf::Color onColor, sf::Color offColor);
        void setText(const std::string & Text);
        void setCallback(std::function<void()> callback);
        void setRotationAngle(float angle);        
        void setSize(float width, float height);
        void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
        bool getState() const;
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    private:
        GUI::Txt _TextBox;
        sf::RectangleShape _BtnBox;
        sf::Color activeColor;
        sf::Color inactiveColor;
        bool isPressed = false;
        std::function<void()> callback;
    };

    class Uxy : public sf::Drawable {
    public:
        Uxy();
        void setPos(float x, float y); 
        sf::Vector2f getPos();
        /** @brief Maneja eventos con restricción de área (clamping) */
        void handleEvent(const sf::Event& event, const sf::RenderWindow& window, sf::FloatRect limit = sf::FloatRect({0,0},{0,0}));
        bool Delete = false;
        bool moving = false;
        sf::FloatRect getBounds() const;
    protected:
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    private:
        friend class Graph;
        sf::CircleShape dotXY;
    };

    class Graph : public sf::Drawable {
    public:
        Graph(float Posx, float Posy, float Width, float Height, std::string x_AxisName = "X", std::string y_AxisName = "Y", int x_Max = 10, int y_Min = -5 , int y_Max = 10, bool Grid = true);

        void setPosnSize(float Posx, float Posy, float Width, float Height);
        void setAxisNameSize(std::string & x_AxisName, std::string & y_AxisName, unsigned int Size);
        void setXmax(int x_Max);
        void setyMin(int y_Min);
        void setyMax(int y_Max);
        void setTextureFromFile(const std::string& filename);
        void setGridStatus(bool DoVisible);
        std::vector<sf::Vector2f> getxyList();
        void deleteDot();
        void updateLine();
        void handleEvent(const sf::Event& event, const sf::RenderWindow& window);

    protected:
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    private:
        void addDotAtX(float mouseX, float mouseY);
        void setLimits(int x_Max, int y_Min, int y_Max);
        
        sf::Texture texture;
        sf::RectangleShape background;
        GUI::Txt xAxisName;
        GUI::Txt yAxisName;
        bool grid;
        int xMax, yMin, yMax;
        int currentBaseVoltage; // Memoria del nivel base para la línea verde

        std::vector<std::unique_ptr<GUI::Uxy>> Dotsxyi;
        sf::VertexArray linesFuncToDraw;
    };

    class TextBox : public sf::Drawable {
    public:
        TextBox(float x, float y, float width, float height, bool numbersOnly = false);
        void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
        void updateCursor();
        std::string getText() const;
        float getFloat() const;
        void setOnEnterCallback(std::function<void(const std::string&)> callback);
    protected:
        void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    private:
        sf::RectangleShape box;
        sf::Font font;
        bool onlyNumbers; 
        sf::Text text;
        bool isActive = false;
        std::string inputString;
        sf::RectangleShape cursor;
        sf::Clock cursorTimer;
        bool cursorVisible = true;
        std::function<void(const std::string&)> onEnterCallback;
    };

    std::string openFileDialog();
}