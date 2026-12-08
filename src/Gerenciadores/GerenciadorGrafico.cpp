#include "../../include/Ente.hpp"
#include "../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include <sstream>

namespace Quatro_Elementos{

    namespace Gerenciadores{

        Gerenciador_Grafico::Gerenciador_Grafico(){     //código adaptado dos alunos Marco Antônio Kochem Vendramin e Raphael Bassil Costa Geraldine do PETECO
            window = new sf::RenderWindow(sf::VideoMode(LARGURA_TELA,ALTURA_TELA),"Castelos_e_ruinas");
            window->setFramerateLimit(144);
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

        bool Gerenciador_Grafico::verificaWindowOpen(){
            if(window->isOpen())
                return true;
            else
                return false;
        }

        void Gerenciador_Grafico::atualizarCamera(const sf::Vector2f centro, const float limiteLargura) {
            sf::Vector2u tamJanela = window->getSize();
            if (tamJanela.y == 0) return;

            // Mantém sempre a proporção exata da janela atual (evita esticar ao maximizar)
            float proporcao = static_cast<float>(tamJanela.x) / static_cast<float>(tamJanela.y);
            
            // Define o nível de zoom (0.55f deixa tudo quase 2x maior; ajuste entre 0.45f e 0.70f)
            float alturaVisivel = ALTURA_TELA * 0.55f;
            float larguraVisivel = alturaVisivel * proporcao;
            camera.setSize(larguraVisivel, alturaVisivel);

            sf::Vector2f posCamera = centro;

            // Impede a câmara de sair fora do limite esquerdo do mapa
            float metadeLargura = larguraVisivel / 2.0f;
            if (posCamera.x < metadeLargura) {
                posCamera.x = metadeLargura;
            }

            // Impede a câmara de sair fora do limite direito (se passar limiteLargura)
            if (limiteLargura > 0.0f && posCamera.x > limiteLargura - metadeLargura) {
                posCamera.x = limiteLargura - metadeLargura;
            }

            // Mantém o chão alinhado na parte inferior do ecrã
            posCamera.y = ALTURA_TELA - (alturaVisivel / 2.0f);

            camera.setCenter(posCamera);
            window->setView(camera);
        }

        void Gerenciador_Grafico::redimensionarCamera(const unsigned int larguraJanela, const unsigned int alturaJanela) {
            if (alturaJanela == 0) return;

            float proporcao = static_cast<float>(larguraJanela) / static_cast<float>(alturaJanela);
            float alturaVisivel = ALTURA_TELA * 0.6f; // use o mesmo fator de zoom que definiu no construtor

            camera.setSize(alturaVisivel * proporcao, alturaVisivel);
            window->setView(camera);
        }

        void Gerenciador_Grafico::resetarCamera() {
            sf::View viewPadrao(sf::FloatRect(0.0f, 0.0f, LARGURA_TELA, ALTURA_TELA));
            window->setView(viewPadrao);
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