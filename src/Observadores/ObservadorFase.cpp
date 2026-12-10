#include "../../include/Observadores/ObservadorFase.hpp"
#include "../../include/Estados/EstadoJogar.hpp"

namespace Quatro_Elementos {

    namespace Observadores {

        ObservadorFase::ObservadorFase(Fases::Fase* fase):
        Observador(), pFase(fase)
        {
            
        }

        ObservadorFase::~ObservadorFase(){
            
        }


        void ObservadorFase::teclaPressionada(const sf::Keyboard::Key tecla){
            switch(tecla){
                case (sf::Keyboard::Escape):
                {
                   //pGEstados->adicionarEstado(IDs::ID::menuPause);
                }
                break;
            }
        }

        void ObservadorFase::teclaSolta(const sf::Keyboard::Key tecla){
            
        }
    }

}