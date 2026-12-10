#include "../../include/Fases/Fase.hpp"
#include "../../include/Jogo.hpp"
#include "../../include/Entidades/Piso.hpp"
#include "../../include/Observadores/ObservadorFase.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        Fase::Fase(IDs::ID ID):
        Ente(sf::Vector2f(0.0f,0.0f),sf::Vector2f(LARGURA_TELA,ALTURA_TELA),ID),lista_entes(),GC(),
        fabricaPersonagens(new Fabricas::FabricaPersonagem()),
        fabricaObstaculos(new Fabricas::FabricaObstaculos()),
        pJogador(NULL),fundo(),observadorFase(new Observadores::ObservadorFase(this))
        {

        }

        Fase::~Fase(){
            if(fabricaPersonagens != NULL){
                delete fabricaPersonagens;
                fabricaPersonagens = NULL;
            }
            if(fabricaObstaculos != NULL){
                delete fabricaObstaculos;
                fabricaObstaculos = NULL;
            }
            if(observadorFase != NULL){
                delete observadorFase;
                observadorFase = NULL;
            }
        }

        void Fase::criarCenario(){
            criarFundo();
            criarEntidades();
        }

        void Fase::criarPiso(sf::Vector2i pos){
             Entidades::Piso* pPiso = new Entidades::Piso(sf::Vector2f(pos.x * TAM_TILE, pos.y * TAM_TILE),sf::Vector2f(TAM_TILE, TAM_TILE));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPiso));
        }
        
        void Fase::criarJogador(sf::Vector2i pos){
            pJogador = static_cast<Entidades::Personagens::Jogador*>(fabricaPersonagens->criarEntidade(IDs::ID::jogador1,sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),sf::Vector2f(60.0f,70.0f)));
            lista_entes.incluirEntidades(pJogador);
            lista_entes.incluirEntidades(pJogador->getArma());
        }

        void Fase::desenharFase(){
            fundo.executar();
            lista_entes.desenhar();
        }


        void Fase::conectaEntidadesGC(){
            GC.conectaEntidades(&lista_entes);
            lista_entes.setJogEnt(pJogador);
        }

        void Fase::executar(){
            sf::Vector2f tamMapa(LARGURA_JOGO, ALTURA_TELA);
            if (pJogador != NULL) {
                pGG->atualizarCamera(pJogador->getPos(), pJogador->getTam(), tamMapa);
            }
            desenharFase();
            lista_entes.percorrer();
            GC.executar();
            lista_entes.verificarMortos();
        }
    }
}