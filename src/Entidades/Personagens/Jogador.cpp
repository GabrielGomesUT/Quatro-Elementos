#include "../../../include/Entidades/Personagens/Jogador.hpp"
#include "../../../include/Entidades/Personagens/Inimigo.hpp"
#include "../../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include "../../../include/Entidades/Itens/Arma.hpp"
#include "../../../include/Observadores/ObservadorJogador.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{                                                                                                                                                                                                                                                                     
            Jogador::Jogador(const sf::Vector2f pos, const sf::Vector2f tam,IDs::ID ID):
            Personagem(pos,tam,ID),pontos(0),podePular(false),vel_lentidao(0.0f),lentidao(false),
            observadorJogador(new Observadores::ObservadorJogador(this))
            {
                inicializaAnimacao();
                inicializa();
                inicializaBarraVida();
            }

            Jogador::Jogador():
            Personagem(sf::Vector2f(0.0f,ALTURA_TELA - 145.0f),sf::Vector2f(50.0f,50.0f),IDs::ID::jogador1),pontos(0),podePular(false),vel_lentidao(0.0f),lentidao(false),
            observadorJogador(new Observadores::ObservadorJogador(this))
            {
                inicializaAnimacao();
                inicializa();
                inicializaBarraVida();
            }
            
            Jogador::~Jogador(){
                delete observadorJogador;
            }

            void Jogador::inicializa(){
                num_vidas = VIDA_JOGADOR;
                vida_max = VIDA_JOGADOR;
                ativo = true;
                pontos = 0;
                vel = sf::Vector2f(0.0f,0.0f);
                podePular = false;
                lentidao = false;
                podeAndar =false;
                if(pArma != NULL)
                    pArma->setDano(DANO_JOGADOR);
            }

            /*void Jogador::inicializa(std::ifstream& buffer){
                Personagem::inicializa(buffer);
                buffer >> pontos >> podePular >> vel_lentidao >> lentidao;
            }*/

            void Jogador::inicializaAnimacao(){
                animacao.addAnimacao("../../../assets/Jogador/ATTACK 1.png", "ATTACK 1", 8,  0.10f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/ATTACK 2.png", "ATTACK 2", 9,  0.10f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/ATTACK 3.png", "ATTACK 3", 10, 0.10f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/BLOCK.png",    "BLOCK",    6,  0.12f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/HURT.png",     "HURT",     7,  0.10f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/DEATH.png",    "DEATH",    15, 0.12f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/JUMP-START.png",      "JUMP-START",      3, 0.12f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/JUMP-TRANSITION.png", "JUMP-TRANSITION", 3, 0.12f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/JUMP-FALL.png",       "JUMP-FALL",       3, 0.12f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/RUN.png",  "RUN",  8, 0.10f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f));
                animacao.addAnimacao("../../../assets/Jogador/IDLE.png", "IDLE", 14, 0.15f, sf::Vector2f(4.0f, 2.6f),sf::Vector2f(16.0f, 23.0f)); 
            }

            void Jogador::atualizaAnimacao(){
                if (num_vidas <= 0) {
                    animacao.atualizar(paraEsquerda, "DEATH");
                }
                else if (atacando) {
                    animacao.atualizar(paraEsquerda, "ATTACK1");
                }
                else if (!podePular && std::abs(this->vel.y) > 1.0f) {
                    if (this->vel.y < -50.0f) {
                        animacao.atualizar(paraEsquerda, "JUMP-START");
                    } else if (this->vel.y <= 50.0f) {
                        animacao.atualizar(paraEsquerda, "JUMP-TRANSITION");
                    } else {
                        animacao.atualizar(paraEsquerda, "JUMP-FALL");
                    }
                }
                else if (podeAndar) {
                    animacao.atualizar(paraEsquerda, "RUN");
                }
                else {
                    animacao.atualizar(paraEsquerda, "IDLE");
                }
            }

            void Jogador::recuperaAtributos(){
                num_vidas = VIDA_JOGADOR;
                vida_max = VIDA_JOGADOR;
                ativo = true;
                vel = sf::Vector2f(0.0f,0.0f);
                podePular = false;
                lentidao = false;
                podeAndar =false;
            }

            void Jogador::colisao(Inimigo* pIn,sf::Vector2f ds){
                float invasaoX = fabs(ds.x);
                float invasaoY = fabs(ds.y);
                if(invasaoX < invasaoY){ // colisão lateral
                    if(this->getPos().x < pIn->getPos().x){
                        this->setPos(sf::Vector2f((this->getPos().x - invasaoX),this->getPos().y));
                    }
                    else{
                        this->setPos(sf::Vector2f((this->getPos().x + invasaoX),this->getPos().y));
                    }
                    pIn->danificar(this);
                }
                else{    //colisao vertical
                    if(this->getPos().y < pIn->getPos().y){  //piso
                        this->setPos(sf::Vector2f(this->getPos().x,(this->getPos().y - invasaoY)));
                        this->setPodePular(true);
                        this->setVelY(0.0f);
                        this->pular();
                        pIn->operator--();
                        if(pIn->getID() == IDs::ID::cavaleiro)
                            setPontos(3);
                        else if(pIn->getID() == IDs::ID::zumbi)
                            setPontos(5);
                        else if(pIn->getID() == IDs::ID::dragao)
                            setPontos(7);
                    }
                }
            }

            void Jogador::setPodePular(bool b){
                podePular = b;
            }

            void Jogador::desaceleracao(float f_lent){
                if(f_lent > 0){
                    lentidao = true;
                    vel_lentidao = f_lent;
                }
            }

            void Jogador::pular(){
                if(podePular){
                    this->setVelY(VELOCIDADE_PULO);
                }
            }

            void Jogador::setPontos(int pTs){
                pontos+=pTs;
            }

            int Jogador::getPontos(){
                return pontos;
            }

            void Jogador::mover(){
                setPodePular(false);
                if(lentidao)
                    vel.x = vel_lentidao;
                else
                    vel.x = VELOCIDADE_JOGADOR_X; 
                    
                lentidao = false;
                if(podeAndar)
                    atualizaPosicao();
                gravidade();
            }
            void Jogador::salvar(){
                /*Personagem::salvarDataBuffer();
                if(buffer != nullptr){
                    *buffer << pontos << " " << podePular << " " << vel_lentidao << " " << lentidao << "\n";
                }*/
            }
            void Jogador::executar(){
                mover();
                atualizaBarraVida();
                atualizaAnimacao();
            }
        }
    }
}