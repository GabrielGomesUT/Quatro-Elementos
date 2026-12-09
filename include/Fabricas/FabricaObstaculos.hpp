#pragma once
#include "FabricaEntidade.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Obstaculos{
            class Obstaculos;
        }
    }

    namespace Fabricas{

        class FabricaObstaculos : public FabricaEntidade {
        private:
            
        public:
            FabricaObstaculos();
            ~FabricaObstaculos();
            Entidades::Entidade* criarEntidade(const IDs::ID ID, sf::Vector2f pos,sf::Vector2f tam);
        };
    }
}