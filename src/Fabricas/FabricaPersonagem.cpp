#include "../../include/Fabricas/FabricaPersonagens.hpp"
#include "../../include/Entidades/Personagens/Inimigo.hpp"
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
                novaEntidade = pJog1;
            }
            else if (ID == IDs::ID::jogador2) {
                pJog2 = new Entidades::Personagens::Jogador(pos,tam,ID);
                novaEntidade = pJog2;
            }
            else if (ID == IDs::ID::ArmaJogador){
                Entidades::Itens::Arma* arma = new Entidades::Itens::Arma(ID,pJog1);
                if(pJog1 != NULL){
                    pJog1->setArma(arma);
                }
                novaEntidade = arma;
            }

            if (novaEntidade != NULL) {
                quantidade++;
            }
            
            return novaEntidade;
        }
    }
}