#pragma once
#include <vector>
#include "../Botoes/Texto.hpp"
#include <SFML/Graphics.hpp>

#define LARGURA_TELA 1920.0f
#define ALTURA_TELA 1080.0f
#define LARGURA_JOGO 3000.0f

namespace Quatro_Elementos{

    class Ente;
    
    namespace Gerenciadores{

        class Gerenciador_Grafico{    //código adaptado dos alunos Marco Antônio Kochem Vendramin e Raphael Bassil Costa Geraldine do PETECO
        private:
            sf::RenderWindow *window;
            sf::View camera;
            static Gerenciador_Grafico* pGrafico;
            Gerenciador_Grafico(); // padrao de projeto Singleton
        public:
            ~Gerenciador_Grafico();
            sf::RenderWindow* getWindow();
            sf::View getCamera();
            void atualizarCamera(const sf::Vector2f posJogador, const sf::Vector2f tamJogador, const sf::Vector2f tamMapa,float zoom = 2.0f);
            void resetarCamera();
            void desenharEnte(Ente* pE);
            void desenharTexto(Botoes::Texto* pText);
            void desenharTitulo(sf::RectangleShape titulo);
            static Gerenciador_Grafico* getGerenciadorGrafico();
            bool verificaWindowOpen();
            sf::Texture* carregarTextura(const char* caminhoTextura);
            sf::Font* carregarFonte(const char* caminhoFonte);
            void mostrar();
            void limpaWindow();
            void closeWindow();
        };
    }
}
