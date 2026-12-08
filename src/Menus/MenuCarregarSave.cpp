#include "../../include/Menus/MenuCarregarSave.hpp"
#include "../../include/Botoes/BotaoTexto.hpp"
#include "../../include/Gerenciadores/GerenciadorEstados.hpp"
#include "../../include/Estados/EstadoJogar.hpp"

namespace Quatro_Elementos{

    namespace Menus{

        MenuCarregarSave::MenuCarregarSave():
        Menu(sf::Vector2f(0.0f,0.0f),sf::Vector2f(LARGURA_TELA,ALTURA_TELA),IDs::ID::menuCarregarSave),slot(NULL){
            criarFundo();
            criarSlots();
            criarBotoes();
        }


        MenuCarregarSave::~MenuCarregarSave(){
            if(slot != NULL){
                delete slot;
                slot = NULL;
            }
        }   

        
        void MenuCarregarSave::criarBotoes(){
            float posBotaoX = LARGURA_TELA / 2.0f - TAM_BOTAO_X / 2.0f;
            float espacamento = 90.0f;
            Botoes::BotaoTexto* carregar = new Botoes::BotaoTexto("Carregar Save",sf::Vector2f(posBotaoX,ALTURA_TELA/2.0f + espacamento*3),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::Yellow);
            Botoes::BotaoTexto* apagar = new Botoes::BotaoTexto("Apagar Save",sf::Vector2f(posBotaoX,ALTURA_TELA/2.0f + espacamento *4),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::Yellow);
            Botoes::BotaoTexto* voltar = new Botoes::BotaoTexto("Voltar", sf::Vector2f(posBotaoX, ALTURA_TELA / 2.0f + espacamento * 5), sf::Vector2f(TAM_BOTAO_X, TAM_BOTAO_Y), sf::Color::Yellow);
            adicionaBotao(static_cast<Botoes::Botao*>(carregar));
            adicionaBotao(static_cast<Botoes::Botao*>(apagar));
            adicionaBotao(static_cast<Botoes::Botao*>(voltar));
            inicializaIterador();
        }

        void MenuCarregarSave::criarSlots(){
            float posX = LARGURA_TELA / 2.0f - TAM_BOTAO_X / 2.0f;
            float posY = ALTURA_TELA / 2.0f - 30.0f;
            slot = new Botoes::BotaoTexto("Slot 1",sf::Vector2f(posX,posY),sf::Vector2f(TAM_BOTAO_X,TAM_BOTAO_Y),sf::Color::White);
        }

        void MenuCarregarSave::criarFundo(){
            sf::Texture* tex = pGG->carregarTextura("../assets/cenario1.png");
            if (tex != NULL) {
                corpo.setTexture(tex);
                float proporcaoJanela = LARGURA_TELA/ ALTURA_TELA;
                int alturaTex = tex->getSize().y;
                int larguraProporcional = static_cast<int>(alturaTex * proporcaoJanela);
                corpo.setTextureRect(sf::IntRect(0, 0, larguraProporcional, alturaTex));
                corpo.setFillColor(sf::Color(100, 100,100));
            }
        }

        void MenuCarregarSave::desenharSlots() {
            if(slot != NULL){
                slot->executar();
            }
        }

        void MenuCarregarSave::carregarSave() {
            /*std::ifstream arquivo;
            arquivo.open("../arquivo/save.txt");
            if(!arquivo.is_open() || arquivo.peek() == std::ifstream::traits_type::eof())
                return;
            int idFase = 0;
            arquivo >> idFase;
            arquivo.close();
            Gerenciadores::Gerenciador_Estados* pGEstados = Gerenciadores::Gerenciador_Estados::getGerenciadorEstados();
            if (pGEstados == NULL) 
                return;
            pGEstados->setCaminhoArquivo("../arquivo/save.txt");
            pGEstados->trocarEstado(static_cast<IDs::ID>(idFase));*/
        }

        void MenuCarregarSave::apagarSave() {
            
        }

        void MenuCarregarSave::selecionar() {
            if (listaBotao.empty()) return;

            Gerenciadores::Gerenciador_Estados* pGEstados = Gerenciadores::Gerenciador_Estados::getGerenciadorEstados();
            if (pGEstados == NULL) return;

            int indice = std::distance(listaBotao.begin(), it);
            switch (indice) {
                case 0:
                    carregarSave();
                    break;
                case 1:
                    apagarSave();
                    break;
                case 2:
                    pGEstados->removerEstado();
                    break;
            }
            
        }

        void MenuCarregarSave::executar(){
            Gerenciadores::Gerenciador_Grafico* pGG = pGG->getGerenciadorGrafico();
            pGG->resetarCamera();
            desenhar();
            desenharBotoes();
            desenharSlots();
        }
    }
}