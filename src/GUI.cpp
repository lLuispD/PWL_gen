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

#include "GUI.hpp" 
#include <iostream>
#include <windows.h>
#include <commdlg.h>

#define fontAddress "assets/fonts/arial.ttf"

// --- GUI::Txt ---
GUI::Txt::Txt() : text(font) { loadFont(fontAddress); }
bool GUI::Txt::loadFont(const std::string& path) {
    if (font.openFromFile(path)) return fontLoaded = true;
    if (font.openFromFile("../" + path)) return fontLoaded = true;
    return false;
}
void GUI::Txt::setText(const std::string& str) { text.setString(str); }
void GUI::Txt::setCharacterSize(unsigned int s) { text.setCharacterSize(s); }
void GUI::Txt::setPosition(float x, float y) { text.setPosition({x, y}); }
void GUI::Txt::setRotationAngle(float a) { text.setRotation(sf::degrees(-a)); }
void GUI::Txt::setSize(unsigned int s) { text.setCharacterSize(s); }
sf::Vector2f GUI::Txt::getBounds() { auto b = text.getGlobalBounds(); return {b.size.x, b.size.y}; }
void GUI::Txt::draw(sf::RenderTarget& t, sf::RenderStates s) const { if (fontLoaded) t.draw(text, s); }

// --- GUI::Btn ---
GUI::Btn::Btn() { setSize(130, 40); setColorsOnOff(sf::Color(85, 85, 85), sf::Color(0, 170, 170)); }
void GUI::Btn::setPosition(float x, float y) { _BtnBox.setPosition({x, y}); _TextBox.setPosition(x + 10, y + 8); }
void GUI::Btn::setColorsOnOff(sf::Color on, sf::Color off) { activeColor = on; inactiveColor = off; _BtnBox.setFillColor(off); }
void GUI::Btn::setText(const std::string& Text) { _TextBox.loadFont(fontAddress); _TextBox.setText(Text); _TextBox.setSize(16); }
void GUI::Btn::setCallback(std::function<void()> cb) { callback = cb; }
void GUI::Btn::setRotationAngle(float a) { _BtnBox.setRotation(sf::degrees(a)); }
void GUI::Btn::setSize(float w, float h) { _BtnBox.setSize({w, h}); }
bool GUI::Btn::getState() const { return isPressed; }
void GUI::Btn::handleEvent(const sf::Event& e, const sf::RenderWindow& w) {
    sf::Vector2f m = w.mapPixelToCoords(sf::Mouse::getPosition(w));
    if (const auto* mb = e.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left && _BtnBox.getGlobalBounds().contains(m)) {
            isPressed = true; _BtnBox.setFillColor(activeColor); if (callback) callback();
        }
    } else if (e.is<sf::Event::MouseButtonReleased>()) { isPressed = false; _BtnBox.setFillColor(inactiveColor); }
}
void GUI::Btn::draw(sf::RenderTarget& t, sf::RenderStates s) const { t.draw(_BtnBox, s); t.draw(_TextBox, s); }

// --- GUI::Uxy ---
GUI::Uxy::Uxy() { dotXY.setRadius(5); dotXY.setOrigin({5, 5}); dotXY.setOutlineThickness(1); dotXY.setOutlineColor(sf::Color::White); dotXY.setFillColor(sf::Color::Transparent); }
void GUI::Uxy::setPos(float x, float y) { dotXY.setPosition({x, y}); }
sf::Vector2f GUI::Uxy::getPos() { return dotXY.getPosition(); }
sf::FloatRect GUI::Uxy::getBounds() const { return dotXY.getGlobalBounds(); }
void GUI::Uxy::handleEvent(const sf::Event& e, const sf::RenderWindow& w, sf::FloatRect limit) {
    sf::Vector2f m = w.mapPixelToCoords(sf::Mouse::getPosition(w));
    if (moving) {
        if (limit.size.x > 0 && limit.size.y > 0) {
            m.x = std::clamp(m.x, limit.position.x, limit.position.x + limit.size.x);
            m.y = std::clamp(m.y, limit.position.y, limit.position.y + limit.size.y);
        }
        dotXY.setPosition(m);
    }
    if (const auto* mb = e.getIf<sf::Event::MouseButtonPressed>()) {
        if (dotXY.getGlobalBounds().contains(m)) {
            if (mb->button == sf::Mouse::Button::Left) moving = true;
            if (mb->button == sf::Mouse::Button::Middle) Delete = true;
        }
    } else if (e.is<sf::Event::MouseButtonReleased>()) moving = false;
}
void GUI::Uxy::draw(sf::RenderTarget& t, sf::RenderStates s) const { t.draw(dotXY, s); }

// --- GUI::Graph ---
GUI::Graph::Graph(float x, float y, float w, float h, std::string xN, std::string yN, int xM, int yMi, int yMa, bool g)
    : grid(g), xMax(xM), yMin(yMi), yMax(yMa), currentBaseVoltage(yMi) {
    linesFuncToDraw.setPrimitiveType(sf::PrimitiveType::LineStrip);
    background.setFillColor(sf::Color(15, 15, 15));
    setPosnSize(x, y, w, h);
    setAxisNameSize(xN, yN, 20);
    setLimits(xM, yMi, yMa);
}

void GUI::Graph::setPosnSize(float x, float y, float w, float h) {
    background.setSize({w - 150, h - 150});
    background.setPosition({x + 80, y + 40});
    yAxisName.setPosition(x + 80 + (w-150)/2.5f, y + h - 50);
    xAxisName.setPosition(x , y + 75 + (h-150)/2.5f);
    xAxisName.setRotationAngle(90);
}

void GUI::Graph::setAxisNameSize(std::string& xN, std::string& yN, unsigned int s) {
    yAxisName.setText(xN); yAxisName.setSize(s);
    xAxisName.setText(yN); xAxisName.setSize(s);
}

void GUI::Graph::setXmax(int m) { setLimits(m, yMin, yMax); }
void GUI::Graph::setyMin(int m) { setLimits(xMax, m, yMax); }
void GUI::Graph::setyMax(int m) { setLimits(xMax, yMin, m); }

void GUI::Graph::setLimits(int xM, int yMi, int yMa) {
    xMax = (xM <= 0) ? 1 : xM;
    
    // Lógica de alineación de base solicitada:
    // Si el nuevo límite mínimo es mayor que el voltaje base actual, la base sube.
    // Si el nuevo límite mínimo es menor, la línea se queda donde estaba (memoria).
    if (yMi > currentBaseVoltage) currentBaseVoltage = yMi;
    
    yMin = yMi; yMax = yMa;
    Dotsxyi.clear();

    // Calcular posición Y en píxeles para el voltaje base actual
    float rangeY = static_cast<float>(yMax - yMin);
    if (rangeY == 0) rangeY = 1.0f;
    float pixelBaseY = background.getPosition().y + background.getSize().y - 
                      ((currentBaseVoltage - yMin) * (background.getSize().y / rangeY));

    // Asegurar que la base no se salga del fondo por errores de cálculo
    pixelBaseY = std::clamp(pixelBaseY, background.getPosition().y, background.getPosition().y + background.getSize().y);

    auto start = std::make_unique<GUI::Uxy>();
    start->setPos(background.getPosition().x, pixelBaseY);
    Dotsxyi.push_back(std::move(start));

    auto end = std::make_unique<GUI::Uxy>();
    end->setPos(background.getPosition().x + background.getSize().x, pixelBaseY);
    Dotsxyi.push_back(std::move(end));
}

void GUI::Graph::setTextureFromFile(const std::string& filename) {
    if (texture.loadFromFile(filename)) {
        background.setFillColor(sf::Color::White);
        background.setTexture(&texture);
    } else {
        std::cerr << "Error: No se pudo cargar la imagen " << filename << std::endl;
    }
}

void GUI::Graph::setGridStatus(bool DoVisible) { grid = DoVisible; }

void GUI::Graph::addDotAtX(float mx, float my) {
    auto it = std::upper_bound(Dotsxyi.begin(), Dotsxyi.end(), mx, 
        [](float val, const std::unique_ptr<GUI::Uxy>& d) { return val < d->getPos().x; });
    auto d = std::make_unique<GUI::Uxy>();
    d->setPos(mx, my);
    Dotsxyi.insert(it, std::move(d));
}

void GUI::Graph::handleEvent(const sf::Event& e, const sf::RenderWindow& w) {
    sf::Vector2f m = w.mapPixelToCoords(sf::Mouse::getPosition(w));
    sf::FloatRect bounds = background.getGlobalBounds();

    if (bounds.contains(m)) {
        if (const auto* mb = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (mb->button == sf::Mouse::Button::Right) addDotAtX(m.x, m.y);
        }
    }
    for (auto& d : Dotsxyi) d->handleEvent(e, w, bounds);
    updateLine(); 
}

void GUI::Graph::updateLine() {
    // Mantener inyectividad (orden en X)
    std::sort(Dotsxyi.begin(), Dotsxyi.end(), [](const auto& a, const auto& b){
        return a->getPos().x < b->getPos().x;
    });

    linesFuncToDraw.clear();
    for (auto& d : Dotsxyi) linesFuncToDraw.append({ d->getPos(), sf::Color::Green });
}

void GUI::Graph::deleteDot() {
    Dotsxyi.erase(std::remove_if(Dotsxyi.begin(), Dotsxyi.end(), [](const auto& d){ return d->Delete; }), Dotsxyi.end());
}

void GUI::Graph::draw(sf::RenderTarget& t, sf::RenderStates s) const {
    t.draw(background, s);
    t.draw(xAxisName); t.draw(yAxisName);

    sf::VertexArray gridLines(sf::PrimitiveType::Lines);
    static GUI::Txt label; label.setSize(12);

    int rangeY = yMax - yMin; if(rangeY == 0) rangeY = 1;
    float stepY = background.getSize().y / rangeY;
    for (int i = 0; i <= rangeY; ++i) {
        float yPos = background.getPosition().y + background.getSize().y - (i * stepY);
        gridLines.append({{background.getPosition().x, yPos}, sf::Color(60, 60, 60)});
        gridLines.append({{background.getPosition().x + background.getSize().x, yPos}, sf::Color(60, 60, 60)});
        label.setText(std::to_string(yMin + i));
        label.setPosition(background.getPosition().x - 40, yPos - 8);
        t.draw(label, s);
    }

    float stepX = background.getSize().x / xMax;
    for (int i = 0; i <= xMax; ++i) {
        float xPos = background.getPosition().x + (i * stepX);
        gridLines.append({{xPos, background.getPosition().y}, sf::Color(60, 60, 60)});
        gridLines.append({{xPos, background.getPosition().y + background.getSize().y}, sf::Color(60, 60, 60)});
        label.setText(std::to_string(i));
        label.setPosition(xPos - 5, background.getPosition().y + background.getSize().y + 5);
        t.draw(label, s);
    }

    if(grid) t.draw(gridLines, s);
    t.draw(linesFuncToDraw, s);
    for (auto& d : Dotsxyi) t.draw(*d, s);
}

std::vector<sf::Vector2f> GUI::Graph::getxyList() {
    std::vector<sf::Vector2f> res;
    for (auto& d : Dotsxyi) {
        sf::Vector2f p = d->getPos();
        float rx = (p.x - background.getPosition().x) / (background.getSize().x / xMax);
        float ry = yMin + (background.getPosition().y + background.getSize().y - p.y) / (background.getSize().y / (yMax - yMin));
        res.push_back({rx, ry});
    }
    return res;
}

// --- GUI::TextBox ---
GUI::TextBox::TextBox(float x, float y, float w, float h, bool n) : onlyNumbers(n), text(font) {
    box.setSize({w, h}); box.setPosition({x, y}); box.setFillColor(sf::Color::White); box.setOutlineThickness(2);
    if (!font.openFromFile(fontAddress)) {
        if (!font.openFromFile("../" + std::string(fontAddress))) std::cerr << "Font Error" << std::endl;
    }
    text.setCharacterSize(18); text.setFillColor(sf::Color::Black); text.setPosition({x + 5, y + 5});
    cursor.setSize({2.f, 18.f}); cursor.setFillColor(sf::Color::Black);
}
void GUI::TextBox::handleEvent(const sf::Event& e, const sf::RenderWindow& w) {
    sf::Vector2f m = w.mapPixelToCoords(sf::Mouse::getPosition(w));
    if (e.is<sf::Event::MouseButtonPressed>()) {
        isActive = box.getGlobalBounds().contains(m);
        box.setOutlineColor(isActive ? sf::Color::Blue : sf::Color::Black);
    }
    if (!isActive) return;
    if (const auto* te = e.getIf<sf::Event::TextEntered>()) {
        if (te->unicode == 8 && !inputString.empty()) inputString.pop_back();
        else if (te->unicode < 128) { char c = static_cast<char>(te->unicode); if(!onlyNumbers || isdigit(c) || c=='.' || c=='-') inputString += c; }
        text.setString(inputString);
    }
    if (const auto* ke = e.getIf<sf::Event::KeyPressed>()) if (ke->code == sf::Keyboard::Key::Enter && onEnterCallback) onEnterCallback(inputString);
}
void GUI::TextBox::updateCursor() { if (cursorTimer.getElapsedTime().asSeconds() > 0.5f) { cursorVisible = !cursorVisible; cursorTimer.restart(); } }
float GUI::TextBox::getFloat() const { try { return std::stof(inputString); } catch(...) { return 0; } }
void GUI::TextBox::setOnEnterCallback(std::function<void(const std::string&)> cb) { onEnterCallback = cb; }
void GUI::TextBox::draw(sf::RenderTarget& t, sf::RenderStates s) const {
    t.draw(box, s); t.draw(text, s);
    if (isActive && cursorVisible) {
        sf::Vector2f p = text.findCharacterPos(inputString.size());
        const_cast<sf::RectangleShape&>(cursor).setPosition(p); t.draw(cursor, s);
    }
}

std::string GUI::openFileDialog() {
    OPENFILENAMEA ofn; char szF[260] = { 0 }; 
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn); ofn.lpstrFile = szF; ofn.nMaxFile = sizeof(szF);
    ofn.lpstrFilter = "Imagenes (*.jpg, *.png, *.bmp)\0*.jpg;*.png;*.jpeg;*.bmp\0Todos los archivos\0*.*\0"; 
    ofn.nFilterIndex = 1; ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    if (GetOpenFileNameA(&ofn)) return std::string(ofn.lpstrFile);
    return "";
}