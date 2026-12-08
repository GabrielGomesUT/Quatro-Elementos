#include "../../include/Listas/ListaObservadores.hpp"

namespace Quatro_Elementos {

    namespace Listas {

        ListaObservadores::ListaObservadores():
        LOs()
        {

        }

        ListaObservadores::~ListaObservadores(){
            LOs.limpar();
        }

        void ListaObservadores::addObservador(Observadores::Observador* observador){
            LOs.incluirInfo(observador);
        }

        void ListaObservadores::removerObservador(Observadores::Observador* observador){
            LOs.removeElemento(observador);
        }

        void ListaObservadores::removerObservador(int pos){
            //LOs.removerElemento(pos, true);
        }

        int ListaObservadores::getTam(){
            return LOs.getTam();
        }

        Observadores::Observador* ListaObservadores::operator[](int pos){
            return LOs.operator[](pos);
        }

        void ListaObservadores::notificarTeclaPressionada(const sf::Keyboard::Key tecla){
            for(int i = 0; i < LOs.getTam(); i++){
                Observadores::Observador* observador = LOs.operator[](i);
                if(observador->getAtivar()){
                    observador->teclaPressionada(tecla);
                }
                observador = NULL;
            }
        }

        void ListaObservadores::notificarTeclaSolta(const sf::Keyboard::Key tecla){
            for(int i = 0; i < LOs.getTam(); i++){
                Observadores::Observador* observador = LOs.operator[](i);
                if(observador->getAtivar()){
                    observador->teclaSolta(tecla);
                }
                observador = NULL;
            }
        }

        /*void ListaObservadores::notificarMovimentoMouse(const sf::Event::MouseMoveEvent mouse){
            sf::Vector2f posMouse = sf::Vector2f((float)mouse.x, (float)mouse.y);
            for(int i = 0; i < LOs.getTam(); i++){
                Observadores::Observador* observador = LOs.operator[](i);
                if(observador->getAtivar()){
                    observador->moveMouse(posMouse);
                }
                observador = nullptr;
            }
        }

        void ListaObservadores::notificarBotaoMouseSolta(const sf::Mouse::Button botaoMouse){
            for(int i = 0; i < LOs.getTam(); i++){
                Observadores::Observador* observador = LOs.operator[](i);
                if(observador->getAtivar()){
                    observador->botaoMouseSolta(botaoMouse);
                }
                observador = nullptr;
            }
        }*/

    }

}