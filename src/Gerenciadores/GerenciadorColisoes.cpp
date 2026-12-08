//Adaptação do código do monitor Geovanni, com algumas alterações para se adequar à estrutura do projeto.
#include "../../include/Gerenciadores/GerenciadorColisoes.hpp"
#include "../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include "../../include/Entidades/Personagens/Jogador.hpp"
#include "../../include/Entidades/Personagens/Inimigo.hpp"
#include "../../include/Entidades/Obstaculos/Obstaculo.hpp"
#include "../../include/Entidades/Piso.hpp"
#include "../../include/Entidades/Itens/Arma.hpp"
#include "../../include/Listas/ListaEntidades.hpp"
#include "../../include/ID.hpp"
#include <cmath>
//Nesse código, "ds" significa distância de sobreposição, representando a quantidade de sobreposição entre duas entidades em cada eixo (X e Y). 

namespace Quatro_Elementos {
    namespace Gerenciadores {

        Gerenciador_Colisoes::Gerenciador_Colisoes()
        {
            pListaJogadores = new std::vector<Entidades::Personagens::Jogador*>();
            pListaInimigos = new std::vector<Entidades::Personagens::Inimigo*>();
            pListaObstaculos = new std::vector<Entidades::Obstaculos::Obstaculo*>();
            pListaPisos = new std::vector<Entidades::Piso*>();
            pListaArmas = new std::vector<Entidades::Itens::Arma*>();
        }

        Gerenciador_Colisoes::~Gerenciador_Colisoes() {
            if(pListaJogadores != NULL){
                delete pListaJogadores;
                pListaJogadores = NULL;
            }
            if(pListaInimigos != NULL){
                delete pListaInimigos;;
                pListaInimigos = NULL;
            }
            if(pListaObstaculos != NULL){
                delete pListaObstaculos;
                pListaObstaculos = NULL;
            }
            if(pListaPisos != NULL){
                  delete pListaPisos;
                pListaPisos = NULL;
            }
            if(pListaArmas != NULL){
                delete pListaArmas;
                pListaArmas = NULL;
            }
        }

        void Gerenciador_Colisoes::conectaEntidades(Listas::ListaEntidades* LE){
            Entidades::Entidade* pAux;
            for(int i = 0;i < LE->getTam();i++){
                pAux = LE->operator[](i);
                if(pAux->getID() == IDs::ID::jogador1 || pAux->getID() == IDs::ID::jogador2)
                    pListaJogadores->push_back(dynamic_cast<Entidades::Personagens::Jogador*>(pAux));
                //else if((pAux->getID() == IDs::ID::cavaleiro) || (pAux->getID() == IDs::ID::zumbi) || (pAux->getID() == IDs::ID::dragao))
                    //pListaInimigos->push_back(dynamic_cast<Entidades::Personagens::Inimigo*>(pAux));
                //else if((pAux->getID() == IDs::ID::plataforma) || (pAux->getID() == IDs::ID::lama) || (pAux->getID() == IDs::ID::lancaChamas))
                    //pListaObstaculos->push_back(dynamic_cast<Entidades::Obstaculos::Obstaculo*>(pAux));
                else if(pAux->getID() == IDs::ID::piso)
                    pListaPisos->push_back(dynamic_cast<Entidades::Piso*>(pAux));
                else if(pAux->getID() == IDs::ID::ArmaInimigo || pAux->getID() == IDs::ID::ArmaJogador)
                    pListaArmas->push_back(dynamic_cast<Entidades::Itens::Arma*>(pAux));
            }
        }

        sf::Vector2f Gerenciador_Colisoes::calculaColisao(Entidades::Entidade* pE1, Entidades::Entidade* pE2) {
            if (pE1 == NULL || pE2 == NULL) {
                return sf::Vector2f(0.0f, 0.0f);
            }

            sf::Vector2f pos1 = pE1->getPos();
            sf::Vector2f pos2 = pE2->getPos();
            sf::Vector2f tam1 = pE1->getTam();
            sf::Vector2f tam2 = pE2->getTam();

            sf::Vector2f distanciaEntreCentros(std::abs((pos1.x + tam1.x / 2.0f) - (pos2.x + tam2.x / 2.0f)),std::abs((pos1.y + tam1.y / 2.0f) - (pos2.y + tam2.y / 2.0f)));  

            sf::Vector2f somaMetadeRetangulo(tam1.x / 2.0f + tam2.x / 2.0f,tam1.y / 2.0f + tam2.y / 2.0f);

            return sf::Vector2f(distanciaEntreCentros.x - somaMetadeRetangulo.x , distanciaEntreCentros.y - somaMetadeRetangulo.y);
        }

        bool Gerenciador_Colisoes::checaColisao(Entidades::Entidade* pE1, Entidades::Entidade* pE2) {
            if (pE1 == NULL || pE2 == NULL) {
                return false;
            }
            sf::Vector2f ds = calculaColisao(pE1, pE2);
            return (ds.x < 0.0f && ds.y < 0.0f);
        }

        void Gerenciador_Colisoes::tratarColisaoJogadorInimigo() {
            if (pListaJogadores == NULL || pListaInimigos == NULL) return;

            for (std::size_t i = 0; i < pListaJogadores->size(); i++) {
                Entidades::Personagens::Jogador* pJogador = (*pListaJogadores)[i];
                if (pJogador == NULL) continue;

                for (std::size_t j = 0; j < pListaInimigos->size(); j++) {
                    Entidades::Personagens::Inimigo* pInimigo = (*pListaInimigos)[j];
                    if (pInimigo == NULL || !pInimigo->getAtivo()) continue;

                    if (checaColisao(pJogador, pInimigo)) {
                        pJogador->colisao(pInimigo, calculaColisao(pJogador, pInimigo));
                    }
                }
            }
        }


        void Gerenciador_Colisoes::tratarColisaoPersonagemObstaculo() {
            if (pListaObstaculos == NULL) return;

            if (pListaJogadores != NULL) {
                for (std::size_t i = 0; i < pListaJogadores->size(); i++) {
                    Entidades::Personagens::Jogador* pJogador = (*pListaJogadores)[i];
                    
                    if (pJogador != NULL) {
                        for (std::size_t j = 0; j < pListaObstaculos->size(); j++) {
                            Entidades::Obstaculos::Obstaculo* pObs = (*pListaObstaculos)[j];
                            
                            if (pObs != NULL) {
                                if (checaColisao(pJogador,pObs)) {
                                    pObs->colisao(pJogador, calculaColisao(pJogador, pObs));
                                }
                            }
                        }
                    }
                }
            //Funcionalidade: Colisão entre Jogadores e Obstáculos
            }

            if (pListaInimigos != NULL) {
                for (std::size_t i = 0; i < pListaInimigos->size(); i++) {
                    Entidades::Personagens::Inimigo* pInimigo = (*pListaInimigos)[i];
                    
                    if (pInimigo != NULL) {
                        for (std::size_t j = 0; j < pListaObstaculos->size(); j++) {
                            Entidades::Obstaculos::Obstaculo* pObs = (*pListaObstaculos)[j];
                            
                            if (pObs != NULL) {
                                if (checaColisao(pInimigo,pObs)) {
                                    pObs->colisao(pInimigo, calculaColisao(pInimigo, pObs)); 
                                }
                            }
                        }
                    }
                }
            //Funcionalidade: Colisão entre Inimigos e Obstáculos 
            }
        }      
        
        void Gerenciador_Colisoes::tratarColisaoPersonagemPiso(){
            if (pListaPisos == NULL) return;

            if (pListaJogadores != NULL) {
                for (std::size_t i = 0; i < pListaJogadores->size(); i++) {
                    Entidades::Personagens::Jogador* pJogador = (*pListaJogadores)[i];

                    if (pJogador != NULL) {
                        for (std::size_t j = 0; j < pListaPisos->size(); j++) {
                            Entidades::Piso* pPiso = (*pListaPisos)[j];

                            if (pPiso != NULL) {
                                if (checaColisao(pJogador,pPiso)) {
                                    pPiso->colisao(static_cast<Entidades::Personagens::Personagem*>(pJogador), calculaColisao(pJogador, pPiso));
                                }
                            }
                        }
                    }
                }
            }
            //Funcionalidade: Colisão entre Jogadores e Obstáculos

            if (pListaInimigos != NULL) {
                for (std::size_t i = 0; i < pListaInimigos->size(); i++) {
                    Entidades::Personagens::Inimigo* pInimigo = (*pListaInimigos)[i];
                
                    if (pInimigo != NULL) {
                        for (std::size_t j = 0; j < pListaPisos->size(); j++) {
                            Entidades::Piso* pPiso = (*pListaPisos)[j];
                            
                            if (pPiso != NULL) {
                                if (checaColisao(pInimigo,pPiso)) {
                                    pPiso->colisao(static_cast<Entidades::Personagens::Personagem*>(pInimigo), calculaColisao(pInimigo, pPiso)); 
                                }
                            }
                        }
                    }
                }
            }
        }

        void Gerenciador_Colisoes::tratarColisaoBordas(){
            if (pListaJogadores != NULL) {
                for (std::size_t i = 0; i < pListaJogadores->size(); i++) {
                    Entidades::Personagens::Jogador* pJogador = (*pListaJogadores)[i];
                    if(pJogador->getPos().x < 0)
                        pJogador->setPos(sf::Vector2f(0.0f,pJogador->getPos().y));
                    else if((pJogador->getPos().x + pJogador->getTam().x) > LARGURA_JOGO)
                        pJogador->setPos(sf::Vector2f(LARGURA_JOGO - pJogador->getTam().x,pJogador->getPos().y)); 
                    else if (pJogador->getPos().y > ALTURA_TELA + 50.0f) {
                        //pJogador->setNumVida() = 0;
                        pJogador->setAtivo(false);
                    }              
                }
            }
            if (pListaInimigos != NULL) {
                for (std::size_t i = 0; i < pListaInimigos->size(); i++) {
                    Entidades::Personagens::Inimigo* pInimigo = (*pListaInimigos)[i];
                    if(pInimigo->getPos().x < 0)
                        pInimigo->setPos(sf::Vector2f(0.0f,pInimigo->getPos().y));
                    else if((pInimigo->getPos().x + pInimigo->getTam().x) > LARGURA_JOGO)
                        pInimigo->setPos(sf::Vector2f(LARGURA_JOGO - pInimigo->getTam().x,pInimigo->getPos().y)); 
                    else if (pInimigo->getPos().y > ALTURA_TELA + 50.0f) {
                        //pInimigo->setNumVida() = 0;
                        pInimigo->setAtivo(false);
                    }   
                }
            }
            /*if (pListaProjeteis != NULL) {
                for (std::size_t i = 0; i < pListaProjeteis->size(); i++) {
                    Entidades::BolaDeFogo* pProjetil = (*pListaProjeteis)[i];
                    if(pProjetil->getPos().x < 0)
                        pProjetil->desativar();
                    else if((pProjetil->getPos().x + pProjetil->getTam().x) > LARGURA_TELA)
                        pProjetil->desativar();
                    else if (pProjetil->getPos().y > ALTURA_TELA + 50.0f) {
                        pProjetil->desativar();
                    }   
                }
            }*/
        }

        void Gerenciador_Colisoes::tratarColisoesPersArma(){
            if (pListaJogadores == NULL || pListaArmas == NULL) return;

             for (std::size_t j = 0; j < pListaArmas->size(); j++) {
                Entidades::Itens::Arma* pArma = (*pListaArmas)[j];
                if(pArma == NULL) continue;

                for(std::size_t i = 0; i < pListaJogadores->size(); i++) {
                    Entidades::Personagens::Jogador* pJogador = (*pListaJogadores)[i];
                    if (pJogador != NULL && pArma->getAtivo() && pArma->getID() == IDs::ID::ArmaInimigo){
                        if (checaColisao(pJogador, pArma)) {
                            pArma->colidir(static_cast<Entidades::Personagens::Personagem*>(pJogador));
                        }
                    }
                }

                for(std::size_t i = 0; i < pListaInimigos->size(); i++) {
                    Entidades::Personagens::Inimigo* pInimigo = (*pListaInimigos)[i];
                    if (pInimigo != NULL && pArma->getAtivo() && pArma->getID() == IDs::ID::ArmaJogador){
                        if (checaColisao(pInimigo, pArma)) {
                            pArma->colidir(static_cast<Entidades::Personagens::Personagem*>(pInimigo));
                        }
                    }
                }
            }
        }
        
        void Gerenciador_Colisoes::executar() {
            tratarColisaoPersonagemPiso();
            tratarColisaoJogadorInimigo();
            tratarColisaoPersonagemObstaculo();
            tratarColisaoBordas();
            tratarColisoesPersArma();
        }

    }
}
