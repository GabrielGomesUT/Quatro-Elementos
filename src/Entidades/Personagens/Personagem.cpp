#include "../../../include/Entidades/Personagens/Personagem.hpp"
#include "../../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include "../../../include/Entidades/Itens/Arma.hpp"

namespace Quatro_Elementos {

    namespace Entidades {

        namespace Personagens {

            Personagem::Personagem(const sf::Vector2f pos, const sf::Vector2f tam, IDs::ID ID) :
                Entidade(pos, tam, ID),num_vidas(0),vida_max(0),forca(0),podeAndar(false),paraEsquerda(false),
                atacando(false),tempoAtaque(0.0f),duracaoAtaque(0.4f),pArma(NULL),animacao(&corpo),
                barraVida(),
                barraFundo()
            {

            }

            Personagem::~Personagem() {
                pArma = NULL;
            }

            /*void Personagem::inicializa(std::ifstream& buffer) {
                Entidade::inicializa(buffer);
                buffer >> num_vidas >> vida_max >> podeAndar >> paraEsquerda >> atacando >> tempoAtaque >> duracaoAtaque;
                atualizaBarraVida();
            }*/

            /*void Personagem::salvarDataBuffer() {
                Entidade::salvarDataBuffer();
                if (buffer != NULL) {
                    *buffer << num_vidas << " " << vida_max << " " << podeAndar << " " << paraEsquerda << " " << atacando << " " << tempoAtaque << " " << duracaoAtaque << " ";
                }
            }*/

            void Personagem::atacar(const bool Atacando){
                atacando = !atacando;
                if(atacando){
                    tempoAtaque = 0.0f;
                }
            }

            void Personagem::setArma(Itens::Arma* arma) {
                pArma = arma;
                if (pArma != NULL) {
                    pArma->setPersonagem(this);
                    pArma->setTam(sf::Vector2f(getTam().x * 0.9f, getTam().y));
                }
            }

            Itens::Arma* Personagem::getArma() {
                return pArma;
            }

            int Personagem::getNumVida() {
                return num_vidas;
            }

            const float Personagem::getForca() const {
                return forca;
            }

            void Personagem::inicializaBarraVida() {
                barraVida.setSize(sf::Vector2f(50.0f, 6.0f));
                barraVida.setFillColor(sf::Color::Red);
                barraFundo.setSize(sf::Vector2f(50.0f, 6.0f));
                barraFundo.setFillColor(sf::Color(40, 40, 40));
                barraFundo.setOutlineThickness(1.5f);
                barraFundo.setOutlineColor(sf::Color::Black);
            }

            void Personagem::atualizaBarraVida() {
                if (num_vidas > 0) {
                    float proporcao = (float)num_vidas / vida_max;
                    if (proporcao > 1)
                        proporcao = 1;
                    else if (proporcao > 0.5)
                        barraVida.setFillColor(sf::Color::Red);
                    else if (proporcao > 0)
                        barraVida.setFillColor(sf::Color::Yellow);
                    else
                        proporcao = 0;

                    barraVida.setSize(sf::Vector2f(barraFundo.getSize().x * proporcao, barraFundo.getSize().y));
                    float posX = x + (this->getTam().x / 2.0f) - (barraFundo.getSize().x / 2.0f);
                    float posY = y - barraFundo.getSize().y - 6.0f;
                    barraFundo.setPosition(sf::Vector2f(posX, posY));
                    barraVida.setPosition(sf::Vector2f(posX, posY));
                    pGG->desenharTitulo(barraFundo);
                    pGG->desenharTitulo(barraVida);
                }
            }

            void Personagem::operator++() {
                num_vidas++;
            }

            void Personagem::operator--() {
                num_vidas--;
            }

            void Personagem::tomarDano(float dano){
                num_vidas-=dano;
            }

            void Personagem::andar(bool paraEsq) {
                podeAndar = true;
                this->paraEsquerda = paraEsq;
            }

            void Personagem::parar() {
                podeAndar = false;
            }

            void Personagem::atualizaPosicao() {
                if (paraEsquerda) // se o corpo estiver olhando para esquerda, anda para a esquerda, e vice-versa
                    x -= vel.x;
                else
                    x += vel.x;
                corpo.setPosition(x, y);
            }
        }
    }
}
