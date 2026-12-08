#pragma once
#include "../Estados/Estado.hpp"

namespace Quatro_Elementos{

    namespace Fabricas{

        class FabricaEstado{
        protected:
            Estados::Estado* pEstado;
        public:
            FabricaEstado();
            virtual ~FabricaEstado();
            virtual Estados::Estado* criarEstado(const IDs::ID ID) = 0;
        };
    }
}