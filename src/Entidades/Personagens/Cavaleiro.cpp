#include "../../../include/Entidades/Personagens/Cavaleiro.hpp"
#include "../../../include/Entidades/Itens/Arma.hpp"
#include "../../../include/Entidades/Personagens/Jogador.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{

            Cavaleiro::Cavaleiro(const sf::Vector2f pos, const sf::Vector2f tam) :
                Inimigo(pos, tam, IDs::ID::cavaleiro),ferido(false),tempoFerido(0.0f),tempoMorte(0.0f),
                vidasAnteriores(VIDA_CAVALEIRO),
                relogioEstado()
            {
                inicializaAnimacao();
                inicializa();
                inicializaBarraVida();
            }

            Cavaleiro::~Cavaleiro(){

            }

            void Cavaleiro::inicializaAnimacao(){
                const sf::Vector2f escala(3.0f, 2.5f);
                const sf::Vector2f origem(16.0f, 23.0f);
                animacao.addAnimacao("../../../assets/Cavaleiro/IDLE.png",     "IDLE",   8,  0.14f,                  escala, origem);
                animacao.addAnimacao("../../../assets/Cavaleiro/WALK.png",     "WALK",   8,  0.11f,                  escala, origem);
                animacao.addAnimacao("../../../assets/Cavaleiro/ATTACK.png", "ATTACK", 12, TEMPO_TROCA_ATAQUE_CAV, escala, origem);
                animacao.addAnimacao("../../../assets/Cavaleiro/HURT.png",     "HURT",   5,  TEMPO_TROCA_HURT_CAV,   escala, origem);
                animacao.addAnimacao("../../../assets/Cavaleiro/DEATH.png",    "DEATH",  6,  TEMPO_TROCA_DEATH_CAV,  escala, origem);
            }

            void Cavaleiro::inicializa() {
                num_vidas = VIDA_CAVALEIRO;
                vida_max = VIDA_CAVALEIRO;
                vidasAnteriores = VIDA_CAVALEIRO;
                forca = DANO_CAVALEIRO;
                vel = sf::Vector2f(VELOCIDADE_CAVALEIRO_X, 0.0f);
                ativo = true;
                podeAndar = true;
                atacando = false;
                ferido = false;
                tempoAtaque = 0.0f;
                tempoFerido = 0.0f;
                tempoMorte = 0.0f;
                duracaoAtaque = 12 * TEMPO_TROCA_ATAQUE_CAV; // 12 quadros da folha de ataque

                if (pArma != NULL) {
                    pArma->setDano(DANO_CAVALEIRO);
                    pArma->setAtivo(false);
                }
            }

            void Cavaleiro::atualizarEstadosTemporarios(const float dt) {
                // Detecta perda de vida (via ArmaJogador ou pulo na cabeça) para disparar HURT
                if (num_vidas < vidasAnteriores && num_vidas > 0) {
                    ferido = true;
                    tempoFerido = 0.0f;
                }
                vidasAnteriores = num_vidas;

                if (ferido) {
                    tempoFerido += dt;
                    if (tempoFerido >= 5 * TEMPO_TROCA_HURT_CAV) {
                        ferido = false;
                        tempoFerido = 0.0f;
                    }
                }
            }

            void Cavaleiro::mover() {
                vel.x = VELOCIDADE_CAVALEIRO_X;

                // Se morreu ou está atacando, permanece parado em X (o salto já está no sprite)
                if (num_vidas <= 0 || atacando) {
                    parar();
                    gravidade();
                    return;
                }

                if (jogador != NULL) {
                    sf::Vector2f posJogador = jogador->getPos();
                    sf::Vector2f posInimigo = this->getPos();
                    float distX = posJogador.x - posInimigo.x;
                    float distY = posJogador.y - posInimigo.y;

                    // Entrou no raio de ataque: vira para o jogador, para e inicia o golpe
                    if (fabs(distX) <= RAIO_ATAQUE_CAVALEIRO_X && fabs(distY) <= RAIO_ATAQUE_CAVALEIRO_Y) {
                        paraEsquerda = (distX < 0.0f);
                        parar();
                        atacar();
                    }
                    // Entrou no raio de perseguição
                    else if (fabs(distX) <= RAIO_PERSEGUICAO_X && fabs(distY) <= RAIO_PERSEGUICAO_Y) {
                        persegueJogador(posJogador, posInimigo);
                        if (podeAndar)
                            atualizaPosicao();
                    }
                    // Patrulha aleatória fora do raio
                    else {
                        moverAleatorio();
                        if (podeAndar)
                            atualizaPosicao();
                    }
                }
                else {
                    moverAleatorio();
                    if (podeAndar)
                        atualizaPosicao();
                }

                gravidade();
            }

            void Cavaleiro::atualizaAnimacao() {
                if (num_vidas <= 0) {
                    animacao.atualizar(paraEsquerda, "DEATH");
                }
                else if (atacando) {
                    animacao.atualizar(paraEsquerda, "ATTACK");
                }
                else if (ferido) {
                    animacao.atualizar(paraEsquerda, "HURT");
                }
                else if (podeAndar) {
                    animacao.atualizar(paraEsquerda, "WALK");
                }
                else {
                    animacao.atualizar(paraEsquerda, "IDLE");
                }
            }

            void Cavaleiro::atualizarAtaque() {
                if (!atacando || num_vidas <= 0) {
                    if (pArma != NULL) {
                        pArma->setAtivo(false);
                        pArma->setPos(sf::Vector2f(-1000.0f, -1000.0f));
                    }
                    return;
                }

                unsigned int quadro = animacao.getQuadroAtual();

                // Ativa a hitbox da espada somente nos quadros de impacto (6 a 8)
                if (pArma != NULL && animacao.getImgAtual() == "ATTACK" && quadro >= 6 && quadro <= 8) {
                    pArma->setAtivo(true);
                    float offsetX = paraEsquerda ? -pArma->getTam().x : getTam().x;
                    pArma->setPos(sf::Vector2f(getPos().x + offsetX, getPos().y));
                }
                else if (pArma != NULL) {
                    pArma->setAtivo(false);
                    pArma->setPos(sf::Vector2f(-1000.0f, -1000.0f));
                }

                // Finaliza o ciclo completo dos 12 quadros
                if (tempoAtaque >= duracaoAtaque) {
                    atacando = false;
                    tempoAtaque = 0.0f;
                    if (pArma != NULL) {
                        pArma->setAtivo(false);
                        pArma->setPos(sf::Vector2f(-1000.0f, -1000.0f));
                    }
                }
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
                float dt = relogioEstado.restart().asSeconds();

                if (atacando) {
                    tempoAtaque += dt;
                }

                atualizarEstadosTemporarios(dt);
                mover();
                atualizaAnimacao();
                atualizarAtaque();
                atualizaBarraVida();
            }
        }
    }
}