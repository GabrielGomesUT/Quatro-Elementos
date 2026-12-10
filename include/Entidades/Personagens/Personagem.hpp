#pragma once
#include "../Entidade.hpp"
#include "../../Animacoes/Animacao.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Itens{
            class Arma;
        }

        namespace Personagens{

            class Personagem:public Entidade{
            protected:
                int num_vidas;
                int vida_max;
                float forca;
                bool podeAndar;
                bool paraEsquerda;
                bool atacando;
                float tempoAtaque;
                float duracaoAtaque;
                Itens::Arma* pArma;
                Animacoes::Animacao animacao;
                sf::RectangleShape barraVida;
                sf::RectangleShape barraFundo;
                //void inicializa(std::ifstream& buffer);
                
            public:
                Personagem(const sf::Vector2f pos, const sf::Vector2f tam, IDs::ID ID);
                virtual ~Personagem();
                //void salvarDataBuffer();
                virtual void executar() = 0;
                virtual void mover() = 0;
                virtual void salvar() = 0;
                void atacar(const bool Atacando);
                void setArma(Itens::Arma* arma);
                Itens::Arma* getArma();
                int getNumVida();
                const float getForca() const;
                void inicializaBarraVida();
                void atualizaBarraVida();
                void operator++();
                void operator--();
                void tomarDano(float dano);
                void andar(bool paraEsq);
                void parar();
                void atualizaPosicao(); // codigo adaptado dos videos do monitor Lucas Eduardo Bonâncio Skora
            };
        }
    }
}