#pragma once
#include "Personagem.hpp"

#define VIDA_JOGADOR 15
#define VELOCIDADE_JOGADOR_X 2.0f
#define VELOCIDADE_PULO -9.8f
#define DANO_JOGADOR 4

namespace Quatro_Elementos{

    namespace Observadores{
        class ObservadorJogador;
    }

    namespace Entidades{

        namespace Personagens{
            class Inimigo;
            class Jogador:public Personagem{ 
            protected:
                int pontos;
                bool podePular;
                float vel_lentidao;
                bool lentidao;
                Observadores::ObservadorJogador* observadorJogador;
            public:
                Jogador(const sf::Vector2f pos, const sf::Vector2f tam,IDs::ID ID);
                Jogador();
                ~Jogador();
                void inicializa();
                void inicializaAnimacao();
                void atualizaAtaque();
                void atualizaAnimacao();
                void recuperaAtributos();
                void colisao(Inimigo* pIn,sf::Vector2f ds);
                void setPodePular(bool PodePular);
                bool getPodePular();
                void desaceleracao(float f_lent);
                void setPontos(int pTs);
                int getPontos();
                void pular();
                void executar();
                void salvar();
                void mover();   // codigo adaptado dos videos do monitor Giovane Limas Salvi
            };
        }
    }
}