#include "../../../include/Entidades/Itens/Arma.hpp"
#include "../../../include/Entidades/Personagens/Jogador.hpp"
#include "../../../include/Entidades/Personagens/Inimigo.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Itens{

            Arma::Arma(const IDs::ID ID, Personagens::Personagem* pPers) :
                Entidade(sf::Vector2f(-1000.0f, -1000.0f),sf::Vector2f(50.0f, 80.0f),ID),dano(10.0f),pPersonagem(pPers)
            {
                if (pPersonagem != NULL) {
                    dano = pPersonagem->getForca();
                }
            }

            Arma::~Arma() {
                pPersonagem = NULL;
            }

            void Arma::setPersonagem(Personagens::Personagem* pPers) {
                pPersonagem = pPers;
                if (pPersonagem != NULL) {
                    dano = pPersonagem->getForca();
                }
            }

            Personagens::Personagem* Arma::getPersonagem() const {
                return pPersonagem;
            }

            void Arma::setDano(const float dano) {
                this->dano = dano;
            }

            const float Arma::getDano() const {
                return dano;
            }

            void Arma::colidir(Personagens::Personagem* pPers) {
                if (pPers == NULL || pPers == pPersonagem) {
                    return;
                }

                if ((getID() == IDs::ID::ArmaJogador) && (dynamic_cast<Personagens::Inimigo*>(pPers) != NULL )) {
                    Personagens::Inimigo* pInimigo = dynamic_cast<Personagens::Inimigo*>(pPers);
                    if (pInimigo != NULL && pInimigo->getAtivo()) {
                        pInimigo->tomarDano(dano);
                        setAtivo(false);
                        setPos(sf::Vector2f(-1000.0f, -1000.0f));

                        if (pInimigo->getAtivo() && pPersonagem != NULL) {
                            Personagens::Jogador* pJogador = dynamic_cast<Personagens::Jogador*>(pPersonagem);
                            if (pJogador != NULL) {
                                pJogador->setPontos(pInimigo->getPontos());
                            }
                        }
                    }
                }
                else if (getID() == IDs::ID::ArmaInimigo && (pPers->getID() == IDs::ID::jogador1 || pPers->getID() == IDs::ID::jogador2)) {
                    Personagens::Jogador* pJogador = dynamic_cast<Personagens::Jogador*>(pPers);
                    if (pJogador != NULL && pJogador->getAtivo()) {
                        pJogador->tomarDano(dano);
                    }
                }
            }

            void Arma::ativar(const sf::Vector2f posAtaque) {
                ativo = true;
                setPos(posAtaque);
            }

            void Arma::desativar() {
                ativo = false;
                setPos(sf::Vector2f(-1000.0f, -1000.0f));
            }

            void Arma::executar() {
                // A posição da hitbox é controlada diretamente pelo Personagem dono
            }

            void Arma::salvar(){

            }
        }
    }
}