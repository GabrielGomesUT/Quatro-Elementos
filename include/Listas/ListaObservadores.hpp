#pragma once

#include "Lista.hpp"
#include "../Observadores/Observador.hpp"
#include <SFML/Graphics.hpp>

namespace Quatro_Elementos {

    namespace Listas{

        class ListaObservadores{
        private:
            Lista<Observadores::Observador> LOs;
        public:
            ListaObservadores();
            ~ListaObservadores();
            void addObservador(Observadores::Observador* observador);
            void removerObservador(Observadores::Observador* observador);
            void removerObservador(int pos);
            int getTam();
            Observadores::Observador* operator[](int pos);
            void notificarTeclaPressionada(const sf::Keyboard::Key tecla);
            void notificarTeclaSolta(const sf::Keyboard::Key tecla);
            //void notificarMovimentoMouse(const sf::Event::MouseMoveEvent mouse);
            //void notificarBotaoMouseSolta(const sf::Mouse::Button botaoMouse);
        };

    }

}