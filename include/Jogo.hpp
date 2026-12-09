
#pragma once
#include "Fabricas/FabricaPersonagem.hpp"
#include "Gerenciadores/GerenciadorGrafico.hpp"
#include "Gerenciadores/GerenciadorEventos.hpp"
#include "Gerenciadores/GerenciadorEstados.hpp"
#include <stdlib.h>
#include <time.h>

namespace Quatro_Elementos{

    class Jogo{
    private:
        Gerenciadores::Gerenciador_Grafico *GG;
        Gerenciadores::Gerenciador_Eventos *GE;
        Gerenciadores::Gerenciador_Estados *GEs;
    public:
        Jogo();
        ~Jogo();
        void executar();
    };
}