#include "../../include/Fabricas/FabricaEstadoMenu.hpp"
#include "../../include/Estados/EstadoMenu.hpp"

namespace Quatro_Elementos{

    namespace Fabricas{

        FabricaEstadoMenu::FabricaEstadoMenu():
        FabricaEstado(),pEstadoMenu(NULL)
        {

        }

        FabricaEstadoMenu::~FabricaEstadoMenu(){

        }

        Estados::Estado* FabricaEstadoMenu::criarEstado(const IDs::ID ID){
            if((ID == IDs::ID::menuCarregarSave) || (ID == IDs::ID::menuColocacao) || (ID == IDs::ID::menuFim) || (ID == IDs::ID::menuPause) || (ID == IDs::ID::menuPrincipal)){
                pEstadoMenu = new Estados::EstadoMenu(ID);
                pEstado = pEstadoMenu;
            }
            else{
                pEstadoMenu = NULL;
            }
            return pEstadoMenu;
        }
    }
}