#pragma once
#include "Estado.hpp"
#include "../Fases/Fase.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        class EstadoJogar:public Estado{
        private:
            Fases::Fase* pFase;
        public:
            EstadoJogar(const IDs::ID ID);
            ~EstadoJogar();
            void criarFase();
            Fases::Fase* getFase();
            void executar();
        };
    }
}