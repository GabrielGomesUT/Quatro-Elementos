#include "../include/Jogo.hpp"
#include "../include/Menus/MenuPrincipal.hpp"
#include "../include/Entidades/Itens/Arma.hpp"
 
namespace Quatro_Elementos{

    Jogo::Jogo():
    GG(Gerenciadores::Gerenciador_Grafico::getGerenciadorGrafico()),GE(Gerenciadores::Gerenciador_Eventos::getGerenciadorEvento()),GEs(Gerenciadores::Gerenciador_Estados::getGerenciadorEstados())
    {
        if(GEs != NULL){
            GEs->adicionarEstado(IDs::ID::menuPrincipal);
        }
        executar();
    }
    Jogo::~Jogo(){

    }

    void Jogo::executar(){
        while(GG->verificaWindowOpen()){
            GE->executar();

            //GG->atualizarCamera(pJog->getPos(),LARGURA_JOGO);

            GG->limpaWindow();

            GEs->executar();
            
            GG->mostrar();
        }
    }
}