#include "../../include/Fases/Fase.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        Fase::Fase(IDs::ID ID):
        Ente(sf::Vector2f(0.0f,0.0f),sf::Vector2f(LARGURA_TELA,ALTURA_TELA),ID),lista_entes(),GC()
        {

        }

        Fase::~Fase(){

        }

        void Fase::criarCenario(){
            criarInimigos();
            criarObstaculos();
        }

        void Fase::desenharEntidades(){
            desenhar();
            lista_entes.desenhar();
        }


        void Fase::conectaEntidadesGC(){
            GC.conectaEntidades(&lista_entes);
        }

        void Fase::executar(){
            desenharEntidades();
            lista_entes.percorrer();
            GC.executar();
            lista_entes.verificarMortos();
        }
    }
}