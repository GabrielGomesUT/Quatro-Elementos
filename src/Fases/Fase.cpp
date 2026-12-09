#include "../../include/Fases/Fase.hpp"
#include "../../include/Jogo.hpp"
#include "../../include/Entidades/Itens/Arma.hpp"
#include "../../include/Entidades/Piso.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        Fase::Fase(IDs::ID ID):
        Ente(sf::Vector2f(0.0f,0.0f),sf::Vector2f(LARGURA_TELA,ALTURA_TELA),ID),lista_entes(),GC(),
        fabricaPersonagens(new Fabricas::FabricaPersonagem()),
        fabricaObstaculos(new Fabricas::FabricaObstaculos())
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
        }

        void Fase::criarCenario(){
            criarInimigos();
            criarObstaculos();
        }

        void Fase::criarPiso(sf::Vector2i pos){
             Entidades::Piso* pPiso = new Entidades::Piso(sf::Vector2f(pos.x * TAM_TILE, pos.y * TAM_TILE),sf::Vector2f(TAM_TILE, 2 * TAM_TILE));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPiso));
        }
        
        void Fase::criarJogador(sf::Vector2i pos){
            Entidades::Entidade* pJogador = fabricaPersonagens->criarEntidade(IDs::ID::jogador1,
                sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),
                sf::Vector2f(50.0f,60.0f));
            Entidades::Itens::Arma* pArma = new Entidades::Itens::Arma(IDs::ID::ArmaJogador);
            if(pJogador != NULL){
                static_cast<Entidades::Personagens::Personagem*>(pJogador)->setArma(static_cast<Entidades::Itens::Arma*>(pArma));
            }
            lista_entes.incluirEntidades(pJogador);
            lista_entes.incluirEntidades(pArma);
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