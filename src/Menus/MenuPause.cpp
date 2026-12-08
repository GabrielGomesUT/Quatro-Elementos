#include "../../include/Menus/MenuPause.hpp"
#include "../../include/Botoes/BotaoTexto.hpp"
#include "../../include/Gerenciadores/GerenciadorEstados.hpp"

namespace Quatro_Elementos{

    namespace Menus{

        MenuPause::MenuPause(Fases::Fase* pF):Menu(sf::Vector2f(350.0f, 160.0f),sf::Vector2f(1220.0f, 760.0f),IDs::ID::menuPause),pFase(pF){
            criarBotoes();
            criarFundo();
        }

        MenuPause::~MenuPause(){

        }

        void MenuPause::criarBotoes(){
            //float espacamento = 90.0f;
            Botoes::BotaoTexto* continuar = new Botoes::BotaoTexto("Continuar",sf::Vector2f(820.0f, 410.0f),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::Yellow);
            Botoes::BotaoTexto* salvar = new Botoes::BotaoTexto("Salvar",sf::Vector2f(820.0f, 520.0f),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::Yellow);
            Botoes::BotaoTexto* sair = new Botoes::BotaoTexto("Sair",sf::Vector2f(820.0f, 630.0f),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::Yellow);
            adicionaBotao(static_cast<Botoes::Botao*>(continuar));
            adicionaBotao(static_cast<Botoes::Botao*>(salvar));
            adicionaBotao(static_cast<Botoes::Botao*>(sair));
            inicializaIterador();
        }

        void MenuPause::criarFundo(){
            sf::Texture* tex = pGG->carregarTextura("../assets/menuPause.png");
            if (tex != NULL) {
                corpo.setTexture(tex);
            }
            //tex = carregarText("../assets/titulo.png");
            //titulo.setTexture(tex);
        }

        void MenuPause::setFase(Fases::Fase* pFa){
            pFase = pFa;
        }

        Fases::Fase* MenuPause::getFase(){
            return pFase;
        }

        void MenuPause::selecionar() {
            if (listaBotao.empty()) return;

            Gerenciadores::Gerenciador_Estados* pGEstados = Gerenciadores::Gerenciador_Estados::getGerenciadorEstados();
            if (pGEstados == NULL) return;

            int indice = std::distance(listaBotao.begin(), it);
            switch (indice) {
                case 0:
                    pGEstados->removerEstado();
                    break;

                case 1:
                    //pFase->salvarJogada();
                    break;

                case 2:

                    pGEstados->removerEstado();
                    pGEstados->removerEstado();
                    break;
            }
        }

        void MenuPause::executar(){
            pGG->resetarCamera();
            if(pFase != NULL)
                pFase->desenharEntidades();
            this->desenhar();
            this->desenharBotoes();
        }
    }
}