#pragma once
#include "Inimigo.hpp"

#define VIDA_CAVALEIRO 12
#define VELOCIDADE_CAVALEIRO_X 0.9f
#define DANO_CAVALEIRO 3.0f
#define PONTOS_CAVALEIRO 3
#define RAIO_ATAQUE_CAVALEIRO_X 95.0f
#define RAIO_ATAQUE_CAVALEIRO_Y 60.0f
#define TEMPO_TROCA_ATAQUE_CAV 0.08f
#define TEMPO_TROCA_HURT_CAV 0.08f
#define TEMPO_TROCA_DEATH_CAV 0.12f

namespace Quatro_Elementos {

    namespace Entidades {

        namespace Personagens {

            class Cavaleiro : public Inimigo {
            private:
                bool ferido;
                float tempoFerido;
                float tempoMorte;
                int vidasAnteriores;
                sf::Clock relogioEstado;

                void inicializa();
                void inicializaAnimacao();
                void atualizaAnimacao();
                void atualizarAtaque();
                void atualizarEstadosTemporarios(const float dt);

            public:
                Cavaleiro(const sf::Vector2f pos, const sf::Vector2f tam);
                Cavaleiro();
                ~Cavaleiro();

                void mover();
                void danificar(Jogador* pJog);
                int getPontos();
                void salvar();
                void executar();
            };

        }
    }
}