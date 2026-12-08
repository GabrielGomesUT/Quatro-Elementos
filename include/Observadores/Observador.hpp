#pragma once

#include <SFML/Graphics.hpp>

namespace Quatro_Elementos{

    namespace Gerenciadores{
        class Gerenciador_Eventos;
        class Gerenciador_Estados;
    }

    namespace Observadores{

        class Observador{
        protected:
            static Gerenciadores::Gerenciador_Eventos* pEvento;
            static Gerenciadores::Gerenciador_Estados* pGEstados;
        private:
            bool ativar;
        public:
            Observador();
            virtual ~Observador();
            void mudarEstadoAtivar();
            const bool getAtivar() const;
            void removerObservador();
            virtual void teclaPressionada(sf::Keyboard::Key tecla) = 0;
            virtual void teclaSolta(sf::Keyboard::Key tecla) = 0;
        };
    }
}