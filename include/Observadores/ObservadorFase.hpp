#pragma once

#include "Observador.hpp"
#include "../Fases/Fase.hpp"
#include "../Gerenciadores/GerenciadorEstados.hpp"

namespace Quatro_Elementos {

    namespace Observadores {

        class ObservadorFase: public Observador {
        private:
            Fases::Fase* pFase;
        public:
            ObservadorFase(Fases::Fase* fase);
            ~ObservadorFase();
            void teclaPressionada(const sf::Keyboard::Key tecla);
            void teclaSolta(const sf::Keyboard::Key tecla);
        };
    }
}