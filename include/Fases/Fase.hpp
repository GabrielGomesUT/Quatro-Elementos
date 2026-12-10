#pragma once
#include "../Listas/ListaEntidades.hpp"
#include "../Gerenciadores/GerenciadorColisoes.hpp"
#include "../Fabricas/FabricaPersonagem.hpp"
#include "../Fabricas/FabricaObstaculos.hpp"
#include "../../include/Entidades/Itens/Arma.hpp"
#include "../Entidades/Personagens/Jogador.hpp"
#include "../Parallax/Fundo.hpp"

#define TAM_TILE 60.0f

namespace Quatro_Elementos{

    namespace Observadores{
        class ObservadorFase;
    }

    namespace Fases{

        class Fase:public Ente{
        protected:
            Listas::ListaEntidades lista_entes;
            Gerenciadores::Gerenciador_Colisoes GC;
            Fabricas::FabricaPersonagem* fabricaPersonagens;
            Fabricas::FabricaObstaculos* fabricaObstaculos;
            Entidades::Personagens::Jogador* pJogador;
            Parallax::Fundo fundo;
            Observadores::ObservadorFase* observadorFase;

            void criarCenario();
            void criarJogador(sf::Vector2i pos);
            void criarPiso(sf::Vector2i pos);
            virtual void criarEntidades() = 0;
            virtual void criarInimigos(char letra,const sf::Vector2i pos) = 0;
            virtual void criarObstaculos(char letra,const sf::Vector2i pos) = 0;
            virtual void criarFundo() = 0;
        public:
            Fase(IDs::ID ID);
            virtual ~Fase();
            void desenharFase();
            void conectaEntidadesGC();
            virtual void executar();
        };
    }
}