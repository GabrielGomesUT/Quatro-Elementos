#pragma once
#include "../Ente.hpp"
#include "../Listas/ListaEntidades.hpp"
#include "../Gerenciadores/GerenciadorColisoes.hpp"
#include "../Fabricas/FabricaEntidade.hpp"
#define TAM_TILE 60.0f

namespace Quatro_Elementos{

    namespace Fases{

        class Fase:public Ente{
        protected:
            Listas::ListaEntidades lista_entes;
            Gerenciadores::Gerenciador_Colisoes GC;
            Fabricas::FabricaEntidade fabricaEntidade;
            void criarCenario();
            virtual void criarInimigos() = 0;
            virtual void criarObstaculos() = 0;
        public:
            Fase(IDs::ID ID);
            virtual ~Fase();
            void desenharEntidades();
            void conectaEntidadesGC();
            virtual void executar();
        };
    }
}