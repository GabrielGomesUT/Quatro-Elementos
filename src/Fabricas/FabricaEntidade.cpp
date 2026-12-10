#include "../../include/Fabricas/FabricaEntidade.hpp"
#include "../../include/Entidades/Piso.hpp"
#include "../../include/Entidades/Itens/Arma.hpp"

namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaEntidade::FabricaEntidade():
        quantidade(0){

        }

        FabricaEntidade::~FabricaEntidade(){

        }

        int FabricaEntidade::getQuantidade() const{
            return quantidade;
        }
    }
}