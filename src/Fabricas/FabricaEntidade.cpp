#include "../../include/Fabricas/FabricaEntidade.hpp"
#include "../../include/Entidades/Piso.hpp"

namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaEntidade::FabricaEntidade():
        quantidade(0){

        }

        FabricaEntidade::~FabricaEntidade(){

        }

        Entidades::Piso* FabricaEntidade::criarPiso(sf::Vector2f pos, sf::Vector2f tam){
            Entidades::Piso* pPiso = new Entidades::Piso(pos,tam);
            return pPiso;
        }
    }
}