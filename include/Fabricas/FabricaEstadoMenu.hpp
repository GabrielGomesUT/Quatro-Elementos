#pragma once
#include "FabricaEstado.hpp"

namespace Quatro_Elementos{

    namespace Estados{
        class EstadoMenu;
    }

    namespace Fabricas{

        class FabricaEstadoMenu:public FabricaEstado{
        private:
            Estados::EstadoMenu* pEstadoMenu;
        public:
            FabricaEstadoMenu();
            ~FabricaEstadoMenu();
            Estados::Estado* criarEstado(const IDs::ID ID);
        };
    }
}