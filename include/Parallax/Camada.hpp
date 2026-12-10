#pragma once
#include <SFML/Graphics.hpp>

namespace Quatro_Elementos{

    namespace Parallax{

        class Camada{
        private:
            const sf::Vector2f tamJanela;
            sf::IntRect dimensao;
            const float vel;

            sf::Texture* textura;
            sf::RectangleShape fundo;
            sf::RectangleShape fundoAux;

            void trocarTextura();
        public:
            Camada(const sf::Vector2f TamJanela, sf::Texture* Textura, const float Vel);
            ~Camada();
            void desenharCamada(sf::RenderWindow* window);
            void atualizar(const sf::Vector2f ds, const sf::Vector2f posCameraAtual);
        };
    }
}