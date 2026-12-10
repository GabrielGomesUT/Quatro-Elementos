#include "../../include/Fabricas/FabricaEstadoJogar.hpp"
#include "../../include/Estados/EstadoJogar.hpp"

namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaEstadoJogar::FabricaEstadoJogar():
        FabricaEstado(),pEstadoJogar(NULL)
        {

        }

        FabricaEstadoJogar::~FabricaEstadoJogar(){

        }

        Estados::Estado* FabricaEstadoJogar::criarEstado(const IDs::ID ID){
            if((ID == IDs::ID::floresta) || (ID == IDs::ID::inferno)){
                pEstadoJogar = new Estados::EstadoJogar(ID);
                pEstado = pEstadoJogar;
            }
            else{
                pEstadoJogar = NULL;
            }
            return pEstadoJogar;
        }
    }
}