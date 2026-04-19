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

#include "Application.hpp"
#include <iostream>
#include <fstream>
#include <algorithm> 

#define WINDOW_WIDTH    1440
#define WINDOW_HEIGHT   810
#define Upx             45 // Unidad de medida (Grid) para facilitar el posicionamiento

std::unique_ptr<Application> Application::Instance = nullptr;
float Application::DT = 0.0f;

Application::Application() {
    InitWindow();
    LoadContent();
}

Application::~Application() {
    // Los unique_ptr en los vectores se encargan de liberar la memoria automáticamente
}

void Application::Run() {
    m_dtClock.restart();
    while (Window.isOpen()) {
        HandleEvents();
        Update();

        // Color de fondo estilo "Dark Mode"
        Window.clear(sf::Color(13, 17, 31));
        Render();
        Window.display();

        // Actualización del DeltaTime para posibles físicas o animaciones
        DT = m_dtClock.restart().asSeconds();
    }
}

void Application::HandleEvents() {
    // Implementación compatible con SFML 3.0 usando std::optional
    while (const std::optional event = Window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            Window.close();
        }

        // Distribución del evento a todos los componentes interactivos
        for (auto& c : p_Btns)   c->handleEvent(*event, Window);
        for (auto& a : p_TxtBox) a->handleEvent(*event, Window);
        for (auto& a : p_plot)   a->handleEvent(*event, Window);
    }
}

void Application::InitWindow() {
    sf::VideoMode mode({WINDOW_WIDTH, WINDOW_HEIGHT});
    
    // Creación de ventana con título y estilo de cierre
    Window.create(mode, "Diseño de PWL (*.txt)", sf::Style::Close);
    Window.setFramerateLimit(144);
}

void Application::LoadContent() {
    p_Texts.clear(); 
    p_Texts.reserve(6);

    // 1. CONFIGURACIÓN DE ETIQUETAS
    struct LabelCfg { std::string txt; float x, y; };
    std::vector<LabelCfg> cfgs = {
        {"min: ", 1.0f, 3.0f},  {" V", 6.2f, 3.0f},
        {"max: ", 9.0f, 3.0f},  {" V", 14.2f, 3.0f},
        {"Lim: ", 17.0f, 3.0f}, {" ms", 22.2f, 3.0f}
    };

    for (const auto& c : cfgs) {
        auto t = std::make_unique<GUI::Txt>();
        t->setText(c.txt);
        t->setPosition(c.x * Upx, c.y * Upx);
        p_Texts.push_back(std::move(t));
    }

    // 2. INICIALIZACIÓN DEL GRÁFICO
    // Se ubica en la posición (Upx, 5*Upx) con un tamaño proporcional
    auto u = std::make_unique<GUI::Graph>(Upx, 5.0f * Upx, 30.0f * Upx, 12.0f * Upx, "Tiempo ms", "Voltaje V");
    p_plot.push_back(std::move(u));

    // 3. TEXTBOXES (Entrada de límites del gráfico)
    // Cada TextBox tiene un callback que actualiza el gráfico en tiempo real al presionar Enter

    // Y-Min (Voltaje Mínimo)
    auto tb1 = std::make_unique<GUI::TextBox>(3.0f * Upx, 2.0f + 3.0f * Upx, 3.0f * Upx, (float)Upx - 4.0f, true);
    tb1->setOnEnterCallback([this](const std::string& val) { p_plot[0]->setyMin(std::stoi(val)); });
    p_TxtBox.push_back(std::move(tb1));

    // Y-Max (Voltaje Máximo)
    auto tb2 = std::make_unique<GUI::TextBox>(11.0f * Upx, 2.0f + 3.0f * Upx, 3.0f * Upx, (float)Upx - 4.0f, true);
    tb2->setOnEnterCallback([this](const std::string& val) { p_plot[0]->setyMax(std::stoi(val)); });
    p_TxtBox.push_back(std::move(tb2));

    // X-Max (Tiempo total del gráfico)
    auto tb3 = std::make_unique<GUI::TextBox>(19.0f * Upx, 2.0f + 3.0f * Upx, 3.0f * Upx, (float)Upx - 4.0f, true);
    tb3->setOnEnterCallback([this](const std::string& val) { p_plot[0]->setXmax(std::stoi(val)); });
    p_TxtBox.push_back(std::move(tb3));

    // 4. BOTONES DE CONTROL
    
    // Botón: Cargar imagen de fondo para calcar o referenciar señales
    auto btn1 = std::make_unique<GUI::Btn>();
    btn1->setText("Cargar fondo");
    btn1->setPosition((float)Upx, (float)Upx);
    btn1->setCallback([this]() {
        std::string path = GUI::openFileDialog();
        if (!path.empty()) {
            std::replace(path.begin(), path.end(), '\\', '/'); // Compatibilidad de rutas Windows/Linux
            p_plot[0]->setTextureFromFile(path);
            p_plot[0]->setGridStatus(false);
        }
    });
    p_Btns.push_back(std::move(btn1));

    // Botón: Exportar los puntos dibujados a formato Piecewise Linear (PWL)
    auto btn2 = std::make_unique<GUI::Btn>();
    btn2->setText("Exportar *.txt");
    btn2->setPosition(28.0f * Upx, (float)Upx);
    btn2->setCallback([this]() {
        std::ofstream file("PWLsignal.txt");
        if (file.is_open()) {
            auto points = p_plot[0]->getxyList();
            for (const auto& p : points) {
                // Formato: tiempo (s) valor(V)
                file << p.x / 1000.0f << " " << p.y << "\n";
            }
            file.close();
            std::cout << "Archivo PWLsignal.txt generado con éxito." << std::endl;
        }
    });
    p_Btns.push_back(std::move(btn2));
}

void Application::Render() {
    // Dibujo jerárquico de todos los elementos
    for (auto& Text : p_Texts)      Window.draw(*Text);
    for (auto& Button : p_Btns)     Window.draw(*Button);
    for (auto& TextBox : p_TxtBox)  Window.draw(*TextBox);
    for (auto& Plot : p_plot)       Window.draw(*Plot);
}

void Application::Update() {
    // Actualización de estado de componentes
    for (auto& TextBox : p_TxtBox) TextBox->updateCursor();
    
    for (auto& Plot : p_plot) {
        Plot->updateLine(); // Re-calcula la línea que une los puntos
        Plot->deleteDot();  // Limpia puntos eliminados por el usuario
    }
}