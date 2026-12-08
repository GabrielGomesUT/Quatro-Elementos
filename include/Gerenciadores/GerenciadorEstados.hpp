#pragma once
#include <stack>
#include <string>
#include "ID.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        class Estado;
    }

    namespace Fabricas{

        class FabricaEstadoJogar;
        class FabricaEstadoMenu;
    }

    namespace Entidades{
        
        namespace Personagens{

            class Jogador;
        }
    }

    namespace Gerenciadores{

        class Gerenciador_Estados{   // codigo adaptado dos videos do monitor Giovane Limas Salvi
        private:
            std::stack<Estados::Estado*> pilhaEstados;
            Fabricas::FabricaEstadoJogar* fabricaEstadoJogar;
            Fabricas::FabricaEstadoMenu* fabricaEstadoMenu;
            
            static Gerenciador_Estados* pEstado;
            Gerenciador_Estados(); // Padrao Singleton para garantir unicidade do gerenciador de eventos
        public:
            ~Gerenciador_Estados();
            static Gerenciador_Estados* getGerenciadorEstados();
            void adicionarEstado(const IDs::ID ID);
            void removerEstado();
            void trocarEstado(IDs::ID ID);
            Estados::Estado* getEstadoAtual();
            void executar(); 
        };
    }
}