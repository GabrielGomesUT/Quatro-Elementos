#pragma once
#include "FabricaEstado.hpp"

namespace Quatro_Elementos{

    namespace Estados{
        class EstadoJogar;
    }

    namespace Fabricas{

        class FabricaEstadoJogar:public FabricaEstado{
        private:
            Estados::EstadoJogar* pEstadoJogar;
        public:
            FabricaEstadoJogar();
            ~FabricaEstadoJogar();
            Estados::Estado* criarEstado(const IDs::ID ID);
        };
    }
}