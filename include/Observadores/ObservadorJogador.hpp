#pragma once

#include "Observador.hpp"
#include "../Entidades/Personagens/Jogador.hpp"
#include "../Gerenciadores/GerenciadorEstados.hpp"

namespace Quatro_Elementos {

    namespace Observadores {

        class ObservadorJogador: public Observador {
        private:
            Entidades::Personagens::Jogador* pJogador;
        public:
            ObservadorJogador(Entidades::Personagens::Jogador* pJogador);
            ~ObservadorJogador();
            void teclaPressionada(const sf::Keyboard::Key tecla);
            void teclaSolta(const sf::Keyboard::Key tecla);
        };
    }
}