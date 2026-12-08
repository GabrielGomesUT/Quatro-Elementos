#pragma once
#include "Estado.hpp"
#include "../Menus/Menu.hpp"
#include "../Entidades/Personagens/Jogador.hpp"
#include "../Fases/Fase.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        class EstadoMenu:public Estado{
        private:
            Menus::Menu* pMenu;
            void criarMenu();   // codigo adaptado dos videos do monitor Giovane Limas Salvi
        public:
            EstadoMenu(const IDs::ID ID);
            ~EstadoMenu();
            Menus::Menu* getMenu() const;
            Fases::Fase* getFase();
            void executar();
        };
    }
}