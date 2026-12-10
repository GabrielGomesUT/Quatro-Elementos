#include "../../include/Observadores/ObservadorJogador.hpp"
#include "../../include/Estados/EstadoJogar.hpp"

namespace Quatro_Elementos {

    namespace Observadores {

        ObservadorJogador::ObservadorJogador(Entidades::Personagens::Jogador* pJogador):
        Observador(), pJogador(pJogador)
        {
            
        }

        ObservadorJogador::~ObservadorJogador(){
            
        }


        void ObservadorJogador::teclaPressionada(const sf::Keyboard::Key tecla){
            if(pJogador->getAtivo()){
                switch(tecla){
                    case (sf::Keyboard::A):
                    {
                        pJogador->andar(true);
                    }
                        break;
                    case (sf::Keyboard::D):
                    {
                        pJogador->andar(false);
                    }
                        break;
                    case (sf::Keyboard::W):
                    {
                        pJogador->pular();
                    }
                        break;
                    case (sf::Keyboard::Space):
                    {
                        if(pJogador->getPodePular()){
                            pJogador->atacar(true);
                            pJogador->parar();
                        }
                    }
                        break;
                }
            }
        }

        void ObservadorJogador::teclaSolta(const sf::Keyboard::Key tecla){
            if(pJogador->getAtivo()){
                if (tecla == sf::Keyboard::A) {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
                        pJogador->andar(false);
                    else
                        pJogador->parar();
                }
                else if (tecla == sf::Keyboard::D) {
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
                        pJogador->andar(true);
                    else
                        pJogador->parar();
                }
                else if(tecla == sf::Keyboard::Space){
                    pJogador->atacar(false);
                }
            }
        }
    }

}