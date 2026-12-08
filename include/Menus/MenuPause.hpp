#pragma once
#include "Menu.hpp"
#include "../Fases/Fase.hpp"

namespace Quatro_Elementos{

    namespace Menus{

        class MenuPause:public Menu{
        private:
            Fases::Fase* pFase;
            void criarBotoes();
            void criarFundo();
        public:
            MenuPause(Fases::Fase* pF);
            ~MenuPause();
            void setFase(Fases::Fase* pFa);
            Fases::Fase* getFase();
            void selecionar();
            void executar();
        };
    }
}