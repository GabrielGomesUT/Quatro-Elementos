#pragma once
#include "Menu.hpp"

namespace Quatro_Elementos{

    namespace Menus{

        class MenuPrincipal : public Menu{
        private:
            sf::RectangleShape titulo;
            void criarBotoes();
            void criarFundo();
        public:
            MenuPrincipal();
            ~MenuPrincipal();
            void selecionar();
            void executar();
        };
    }
}