#pragma once
#include "Gerenciadores/GerenciadorGrafico.hpp"
#include "Bibliotecas.hpp"
#include <SFML/Graphics.hpp>
#include "ID.hpp"
using namespace std;

namespace Quatro_Elementos{

    class Ente{
    protected:  
        IDs::ID id;
        static Gerenciadores::Gerenciador_Grafico* pGG;
        sf::RectangleShape corpo;
    public:
        Ente(const sf::Vector2f pos,const sf::Vector2f tam,IDs::ID ID);
        virtual ~Ente();
        void desenhar();
        static void setGG(Gerenciadores::Gerenciador_Grafico* pG);
        IDs::ID getID();
        sf::RectangleShape getSprite() const;
        virtual void executar() = 0;
    };
}