#pragma once

#include "GerenciadorGrafico.hpp"
#include "../Entidades/Personagens/Jogador.hpp"
#include "../Listas/ListaObservadores.hpp"

namespace Quatro_Elementos {

    namespace Gerenciadores {

        class Gerenciador_Estados;

        class Gerenciador_Eventos{
        private:
            static Gerenciador_Grafico* pGrafico;
            static Gerenciador_Estados* pGEstado;
            static Listas::ListaObservadores* listaObservador;

            //padrão de projeto singleton
            static Gerenciador_Eventos* pEvento;
            Gerenciador_Eventos();
        public:
            ~Gerenciador_Eventos();
            static Gerenciador_Eventos* getGerenciadorEvento();
            void addObservador(Observadores::Observador* observador);
            void removerObservador(Observadores::Observador* observador);
            void removerObservador(int pos);
            void executar();
        };

    }

}