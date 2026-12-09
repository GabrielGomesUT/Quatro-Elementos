#include "../../include/Fabricas/FabricaObstaculos.hpp"
#include "../../include/Entidades/Obstaculos/Plataforma.hpp"

 namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaObstaculos::FabricaObstaculos():
        FabricaEntidade()
        {

        }

        FabricaObstaculos::~FabricaObstaculos(){

        }

        Entidades::Entidade* FabricaObstaculos::criarEntidade(const IDs::ID ID, sf::Vector2f pos,sf::Vector2f tam){
            Entidades::Entidade* novaEntidade = NULL;
            if (ID == IDs::ID::plataforma) {
                Entidades::Obstaculos::Plataforma* pPlat = new Entidades::Obstaculos::Plataforma(pos,tam);
                novaEntidade = pPlat;
            }

            if (novaEntidade != NULL) {
                quantidade++;
            }
            
            return novaEntidade;
        }
    }
}