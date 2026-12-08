#pragma once
#include "..\Ente.hpp"
#include "..\Gerenciadores\GerenciadorEstados.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        class Estado:public Ente{
        protected:
            static Gerenciadores::Gerenciador_Estados* pGEstado;
        public:
            Estado(const IDs::ID ID);
            virtual ~Estado();
            virtual void executar() = 0;
        };
    }
}