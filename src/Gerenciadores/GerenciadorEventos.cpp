#include "../../include/Gerenciadores/GerenciadorEventos.hpp"
#include "../../include/Gerenciadores/GerenciadorEstados.hpp"

namespace Quatro_Elementos {

    namespace Gerenciadores {

        Gerenciador_Eventos* Gerenciador_Eventos::pEvento = NULL;
        Gerenciador_Grafico* Gerenciador_Eventos::pGrafico = Gerenciador_Grafico::getGerenciadorGrafico();
        Gerenciador_Estados* Gerenciador_Eventos::pGEstado = Gerenciador_Estados::getGerenciadorEstados();
        Listas::ListaObservadores* Gerenciador_Eventos::listaObservador = NULL;

        Gerenciador_Eventos::Gerenciador_Eventos()
        {
            listaObservador = new Listas::ListaObservadores();
            if(listaObservador == nullptr){
                std::cerr << "Error:nao foii possivel criar uma Lista de Observadores" << std::endl;
                exit(1);
            }
        }

        Gerenciador_Eventos::~Gerenciador_Eventos(){
            if(listaObservador){
                delete(listaObservador);
                listaObservador = nullptr;
            }
        }

        Gerenciador_Eventos* Gerenciador_Eventos::getGerenciadorEvento(){
            if(pEvento == nullptr){
                pEvento = new Gerenciador_Eventos();
            }
            return pEvento;
        }

        void Gerenciador_Eventos::addObservador(Observadores::Observador* observador){
            listaObservador->addObservador(observador);
        }

        void Gerenciador_Eventos::removerObservador(Observadores::Observador* observador){
            listaObservador->removerObservador(observador);
        }

        void Gerenciador_Eventos::removerObservador(int pos){
            //listaObservador->removerObservador(pos);
        }

        void Gerenciador_Eventos::executar(){
            sf::Event evento;
            while(pGrafico->getWindow()->pollEvent(evento)){
                if(evento.type == sf::Event::KeyPressed){
                    listaObservador->notificarTeclaPressionada(evento.key.code);
                } 
                else if(evento.type == sf::Event::KeyReleased){
                    listaObservador->notificarTeclaSolta(evento.key.code);
                } 
                else if(evento.type == sf::Event::Closed){
                    pGrafico->closeWindow();
                } 
                /*else if(evento.type == sf::Event::MouseMoved){
                    listaObservador->notificarMovimentoMouse(evento.mouseMove);
                } 
                else if(evento.type == sf::Event::MouseButtonReleased){
                    listaObservador->notificarBotaoMouseSolta(evento.mouseButton.button);
                }*/
            }
        }

    }

}