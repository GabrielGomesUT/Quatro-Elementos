#include "../../../include/Entidades/Personagens/Cavaleiro.hpp"
#include "../../../include/Entidades/Itens/Arma.hpp"
#include "../../../include/Entidades/Personagens/Jogador.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{

            Cavaleiro::Cavaleiro(const sf::Vector2f pos, const sf::Vector2f tam) :
                Inimigo(pos, tam, IDs::ID::cavaleiro)//ferido(false)
            {
                inicializaAnimacao();
                inicializa();
                inicializaBarraVida();
            }

            Cavaleiro::~Cavaleiro(){

            }

            void Cavaleiro::inicializaAnimacao(){
                //const sf::Vector2f escala(3.0f, 2.5f);
                const sf::Vector2f escala(2.8f, 1.9f);
                //const sf::Vector2f origem(getTam().x / 3.1f,getTam().y / 1.95f);
                const sf::Vector2f origem(22.0f, 38.0f);
                animacao.addAnimacao("../assets/Cavaleiro/IDLE.png",     "IDLE",   8,  0.14f,escala, origem);
                animacao.addAnimacao("../assets/Cavaleiro/WALK.png",     "WALK",   8,  0.11f,escala, origem);
                animacao.addAnimacao("../assets/Cavaleiro/ATTACK.png", "ATTACK", 13, TEMPO_TROCA_ATAQUE_CAV, escala, origem);
                animacao.addAnimacao("../assets/Cavaleiro/HURT.png",     "HURT",   5,  TEMPO_TROCA_HURT_CAV,   escala, origem);
                animacao.addAnimacao("../assets/Cavaleiro/DEATH.png",    "DEATH",  6,  TEMPO_TROCA_DEATH_CAV,  escala, origem);
            }

            void Cavaleiro::inicializa() {
                num_vidas = VIDA_CAVALEIRO;
                vida_max = VIDA_CAVALEIRO;;
                forca = DANO_CAVALEIRO;
                vel = sf::Vector2f(VELOCIDADE_CAVALEIRO_X, 0.0f);
                ativo = true;
                podeAndar = true;
                atacando = false;

                if (pArma != NULL) {
                    pArma->setDano(DANO_CAVALEIRO);
                    pArma->setAtivo(false);
                }
            }

            void Cavaleiro::atualizaAnimacao() {
                if (num_vidas <= 0) {
                    animacao.atualizar(paraEsquerda, "DEATH");
                }
                else if (atacando) {
                    animacao.atualizar(paraEsquerda, "ATTACK");
                }
                /*else if (ferido) {
                    animacao.atualizar(paraEsquerda, "HURT");
                }*/
                else if (podeAndar) {
                    animacao.atualizar(paraEsquerda, "WALK");
                }
                else {
                    animacao.atualizar(paraEsquerda, "IDLE");
                }
            }

            void Cavaleiro::mover() {
                vel.x = VELOCIDADE_CAVALEIRO_X;

                if (num_vidas <= 0 || atacando) {
                    parar();
                    return;
                }

                if (jogador != NULL) {
                    sf::Vector2f posJogador = jogador->getPos();
                    sf::Vector2f posInimigo = this->getPos();
                    float distX = posJogador.x - posInimigo.x;
                    float distY = posJogador.y - posInimigo.y;


                    if (fabs(distX) <= RAIO_ATAQUE_CAVALEIRO_X && fabs(distY) <= RAIO_ATAQUE_CAVALEIRO_Y) {
                        paraEsquerda = (distX < 0.0f);
                        parar();
                        atacar(true);
                    }

                    else if (fabs(distX) <= RAIO_PERSEGUICAO_X && fabs(distY) <= RAIO_PERSEGUICAO_Y) {
                        persegueJogador(posJogador, posInimigo);
                        if (podeAndar)
                            atualizaPosicao();
                    }
    
                    else {
                        moverAleatorio();
                        if (podeAndar)
                            atualizaPosicao();
                    }
                }
                gravidade();
            }

            void Cavaleiro::atualizarAtaque() {
                
            }

            void Cavaleiro::danificar(Jogador* pJog) {
                if (pJog != NULL && pJog->getAtivo() && num_vidas > 0) {
                    pJog->tomarDano(DANO_CAVALEIRO);
                }
            }

            int Cavaleiro::getPontos() {
                return PONTOS_CAVALEIRO;
            }

            void Cavaleiro::salvar() {
                /*Inimigo::salvarDataBuffer();
                if (buffer != NULL) {
                    *buffer << "\n";
                }*/
            }

            void Cavaleiro::executar() {
                mover();
                atualizaAnimacao();
                atualizarAtaque();
                atualizaBarraVida();
            }
        }
    }
}