#pragma once
#include "Lista.hpp"
#include "../Entidades/Entidade.hpp"
#include "../Gerenciadores/GerenciadorGrafico.hpp"
#include "../Entidades/Personagens/Jogador.hpp"

namespace Quatro_Elementos{

    namespace Listas{

        class ListaEntidades{
        private:
            Lista<Entidades::Entidade> LEs;
        public:
            ListaEntidades();
            ~ListaEntidades();
            void incluirEntidades(Entidades::Entidade* pEnt);
            void removerEntidades(Entidades::Entidade* pE);
            Entidades::Entidade* operator[](int pos);
            int getTam();
            void setJogEnt(Entidades::Personagens::Jogador* pJ);
            void verificarMortos();
            int getInimigosAtivos();
            void percorrer();
            void desenhar();
        };
    }
}