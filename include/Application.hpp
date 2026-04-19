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
#include <vector>
#include <memory>
#include "GUI.hpp"

/**
 * @brief Clase principal que controla el ciclo de vida de la aplicación (Singleton).
 * * Gestiona la ventana de SFML, el procesamiento de eventos, la actualización de la lógica
 * y el renderizado de todos los componentes de la interfaz de usuario.
 */
class Application {
public:
    Application();
    ~Application();

    /** @brief Inicia el bucle principal del programa (Eventos -> Update -> Render) */
    void Run();

    static std::unique_ptr<Application> Instance; ///< Instancia única de la aplicación
    static float DT; ///< DeltaTime: tiempo transcurrido entre cada frame

    sf::RenderWindow Window; ///< Ventana principal de renderizado

private:
    sf::Clock m_dtClock; ///< Reloj interno para calcular el DeltaTime
     
    void Update();       ///< Actualiza la lógica de los componentes (cursores, líneas, etc.)
    void Render();       ///< Dibuja todos los objetos en pantalla
    void LoadContent();  ///< Inicializa y configura los componentes de la GUI
    void HandleEvents(); ///< Procesa los eventos de entrada (SFML 3.0)
    void InitWindow();   ///< Configura los parámetros de creación de la ventana

    // --- Contenedores de componentes (Memoria gestionada automáticamente) ---
    std::vector<std::unique_ptr<GUI::Txt>>     p_Texts;  ///< Etiquetas de texto estáticas
    std::vector<std::unique_ptr<GUI::Btn>>     p_Btns;   ///< Botones interactivos
    std::vector<std::unique_ptr<GUI::TextBox>> p_TxtBox; ///< Campos de entrada de datos
    std::vector<std::unique_ptr<GUI::Graph>>   p_plot;   ///< Gráfico interactivo
};