#include "../../include/Ente.hpp"
#include "../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include <sstream>

namespace Quatro_Elementos{

    namespace Gerenciadores{

        Gerenciador_Grafico::Gerenciador_Grafico():
        camera(){     //código adaptado dos alunos Marco Antônio Kochem Vendramin e Raphael Bassil Costa Geraldine do PETECO
            window = new sf::RenderWindow(sf::VideoMode(LARGURA_TELA,ALTURA_TELA),"Castelos_e_ruinas");
            window->setFramerateLimit(60);
            window->setKeyRepeatEnabled(false);
            camera = window->getDefaultView();
        }

        Gerenciador_Grafico::~Gerenciador_Grafico(){ 
        
        }

        Gerenciador_Grafico* Gerenciador_Grafico::pGrafico(NULL);

        sf::RenderWindow* Gerenciador_Grafico::getWindow(){
            return window;
        }

        Gerenciador_Grafico* Gerenciador_Grafico::getGerenciadorGrafico(){
            if(pGrafico == NULL)
                pGrafico = new Gerenciador_Grafico();
            return pGrafico;
        }

        sf::View Gerenciador_Grafico::getCamera(){
            return camera;
        }

        bool Gerenciador_Grafico::verificaWindowOpen(){
            if(window->isOpen())
                return true;
            else
                return false;
        }

        void Gerenciador_Grafico::atualizarCamera(const sf::Vector2f posJogador, const sf::Vector2f tamJogador, const sf::Vector2f tamMapa, float zoom) {
            
            sf::Vector2f tamOriginal = window->getDefaultView().getSize();
            camera.setSize(tamOriginal.x / zoom, tamOriginal.y / zoom);
            sf::Vector2f tamTela = camera.getSize();
            sf::Vector2f metadeTela(tamTela.x / 2.0f, tamTela.y / 2.0f);
            sf::Vector2f centro(posJogador.x + tamJogador.x / 2.0f,posJogador.y + tamJogador.y / 2.0f
            );

            if (tamMapa.x > tamTela.x) {
                if (centro.x < metadeTela.x) {
                    centro.x = metadeTela.x;
                } else if (centro.x > tamMapa.x - metadeTela.x) {
                    centro.x = tamMapa.x - metadeTela.x;
                }
            } 
            else{
                centro.x = metadeTela.x;
            }

            if (tamMapa.y > tamTela.y) {
                if (centro.y < metadeTela.y) {
                    centro.y = metadeTela.y;
                } else if (centro.y > tamMapa.y - metadeTela.y) {
                    centro.y = tamMapa.y - metadeTela.y;
                }
            } else {
                centro.y = metadeTela.y;
            }

            camera.setCenter(centro);
            window->setView(camera);
        }

        void Gerenciador_Grafico::resetarCamera() {
            window->setView(window->getDefaultView());
        }

        sf::Texture* Gerenciador_Grafico::carregarTextura(const char* caminhoTextura){
            sf::Texture* text = new sf::Texture();
            if(!text->loadFromFile(caminhoTextura)){
                cerr<<"Nao foi possivel carregar a textura"<<endl;
                delete text;
                text = NULL;
            }
            return text;
        }

        sf::Font* Gerenciador_Grafico::carregarFonte(const char* caminhoFonte){
            sf::Font* font = new sf::Font();
            if(!font->loadFromFile(caminhoFonte)){
                cerr<<"Nao foi possivel carregar a fonte"<<endl;
                font = NULL;
            }
            return font;
        }

        void Gerenciador_Grafico::limpaWindow(){
            window->clear();
        }

        void Gerenciador_Grafico::closeWindow(){
            window->close();
        }

        void Gerenciador_Grafico::mostrar(){
            window->display();
        }

        void Gerenciador_Grafico::desenharEnte(Ente* pE) {
            if (pE != NULL) {
                window->draw(pE->getSprite()); 
            }
            else
                cerr<<"Erro: ponteiro para Ente nulo."<<endl;
        }

        void Gerenciador_Grafico::desenharTexto(Botoes::Texto* pText) {
            if (pText != NULL) {
                window->draw(pText->getTexto()); 
            }
            else
                cerr<<"Erro: ponteiro para Texto nulo."<<endl;
        }

        void Gerenciador_Grafico::desenharTitulo(sf::RectangleShape titulo){
            window->draw(titulo);
        }
    }
}