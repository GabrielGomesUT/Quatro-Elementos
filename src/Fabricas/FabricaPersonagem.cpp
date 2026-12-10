#include "../../include/Fabricas/FabricaPersonagem.hpp"
#include "../../include/Entidades/Personagens/Cavaleiro.hpp"
#include "../../include/Entidades/Personagens/Jogador.hpp"
#include "../../include/Entidades/Itens/Arma.hpp"

 namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaPersonagem::FabricaPersonagem():
        FabricaEntidade(), pJog1(NULL), pJog2(NULL) 
        {

        }

        FabricaPersonagem::~FabricaPersonagem(){

        }

        Entidades::Entidade* FabricaPersonagem::criarEntidade(const IDs::ID ID, sf::Vector2f pos,sf::Vector2f tam){
            Entidades::Entidade* novaEntidade = NULL;
            if (ID == IDs::ID::jogador1) {
                pJog1 = new Entidades::Personagens::Jogador(pos,tam,ID);
                Entidades::Itens::Arma* pArma = new Entidades::Itens::Arma(IDs::ID::ArmaJogador);
                if(pJog1 != NULL){
                    pJog1->setArma(pArma);
                }
                novaEntidade = pJog1;
            }
            else if (ID == IDs::ID::jogador2) {
                pJog2 = new Entidades::Personagens::Jogador(pos,tam,ID);
                novaEntidade = pJog2;
            }
            else if (ID == IDs::ID::cavaleiro){
                Entidades::Personagens::Cavaleiro* cavaleiro = new Entidades::Personagens::Cavaleiro(pos,tam);
                Entidades::Itens::Arma* pArma = new Entidades::Itens::Arma(IDs::ID::ArmaInimigo);
                if(cavaleiro != NULL){
                    cavaleiro->setArma(pArma);
                }
                novaEntidade = cavaleiro;
            }

            if (novaEntidade != NULL) {
                quantidade++;
            }
            
            return novaEntidade;
        }
    }
}