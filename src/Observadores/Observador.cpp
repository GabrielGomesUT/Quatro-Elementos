#include "../../include/Observadores/Observador.hpp"
#include "../../include/Gerenciadores/GerenciadorEventos.hpp"
#include "../../include/Gerenciadores/GerenciadorEstados.hpp"

namespace Quatro_Elementos{

    namespace Observadores{

        Gerenciadores::Gerenciador_Eventos* Observador::pEvento = Gerenciadores::Gerenciador_Eventos::getGerenciadorEvento();
        Gerenciadores::Gerenciador_Estados* Observador::pGEstados = Gerenciadores::Gerenciador_Estados::getGerenciadorEstados();

        Observador::Observador():
        ativar(true)
        {
            pEvento->addObservador(this);
        }

        Observador::~Observador(){
            removerObservador();
        }

        void Observador::removerObservador(){
            pEvento->removerObservador(this);
        }

        void Observador::mudarEstadoAtivar(){
            ativar = !ativar;
        }

        const bool Observador::getAtivar() const{
            return ativar;
        }
    }
}