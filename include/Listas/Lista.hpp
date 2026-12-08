#pragma once
#include <iostream>
using namespace std;
//O desenvolvimento desta classe foi baseado nos slides dados em aula da disciplina de Técnicas de Programação, pelo prof. Dr. Jean Simão, em 2026/2.

namespace Quatro_Elementos{

    namespace Listas{

        template<class TL>
        class Lista{
        private:
            template<class TE>
            class Elemento{
            private:
                Elemento<TE>* pProx;
                TE* pInfo;
            public:
                Elemento();
                ~Elemento();
                void incluir(TE* p);
                void setProx(Elemento<TE>* pE);
                Elemento<TE>* getPRoximo() const; 
                TE* getInfo() const;
            };

            Elemento<TL>* pPrimeiro;
            Elemento<TL>* pAtual;
            int tam;

        public:
            Lista();
            ~Lista();
            void incluirElemento(Elemento<TL>* p);
            void incluirInfo(TL* pInfo);
            void removeElemento(TL* pE);
            void limpar();
            int getTam() const;
            TL* operator[](int pos);
        };

        template<class TL>
        template<class TE>
        Lista<TL>::Elemento<TE>::Elemento(){
            pProx = NULL;
            pInfo = NULL;
        }

        template<class TL>
        template<class TE>
        Lista<TL>::Elemento<TE>::~Elemento(){

        }

        template<class TL>
        template<class TE>
        void Lista<TL>::Elemento<TE>::incluir(TE* p){
            pInfo = p;
        }

        template<class TL>
        template<class TE>
        void Lista<TL>::Elemento<TE>::setProx(Elemento<TE>* pE){
            pProx = pE;
        }

        template<class TL>
        template<class TE>
        Lista<TL>::Elemento<TE>* Lista<TL>::Elemento<TE>::getPRoximo() const{
            return pProx;
        }

        template<class TL>
        template<class TE>
        TE* Lista<TL>::Elemento<TE>::getInfo() const{
            return pInfo;
        }

        template<class TL>
        Lista<TL>::Lista():tam(0){
            pPrimeiro = NULL;
            pAtual = NULL;
        }

        template<class TL>
        Lista<TL>::~Lista(){
            limpar();
        }

        template<class TL>
        void Lista<TL>::incluirElemento(Elemento<TL>* p){
            if(p != NULL){
                if(pPrimeiro == NULL){
                    pPrimeiro = p;
                    pAtual = p;
                }
                else{
                    pAtual->setProx(p);
                    pAtual = p;
                }
                tam++;    
            }
            else
                cerr<<"Ponteiro nulo para incluir"<<endl;
        }

        template<class TL>
        void Lista<TL>::limpar(){
            Elemento<TL>* pAux;
            Elemento<TL>* pAux2;
            pAux = pPrimeiro;
            while(pAux != NULL){
                pAux2 = pAux->getPRoximo();
                delete pAux;
                pAux = pAux2;
            }
            pPrimeiro = NULL;
            pAtual = NULL;
        }

        template<class TL>
        int Lista<TL>::getTam() const{
            return tam;
        }

        template<class TL>
        void Lista<TL>::incluirInfo(TL* pInfo){
            if(pInfo != NULL){
                Elemento<TL>* pAux = NULL;
                pAux = new Elemento<TL>();
                pAux->incluir(pInfo);
                incluirElemento(pAux);
            }
            else
                cerr<<"Ponteiro de informacao nulo"<<endl;
        }

        template<class TL>
        void Lista<TL>::removeElemento(TL* pE){
            if((pE != NULL) && (pPrimeiro != NULL)){
                Elemento<TL>* pAux = NULL;
                if(pPrimeiro->getInfo() == pE){
                    pAux = pPrimeiro;
                    pPrimeiro = pAux->getPRoximo();
                    delete pAux;
                    pAux = NULL;
                    tam--;
                }
                else{
                    for(pAux = pPrimeiro ; pAux->getPRoximo() != NULL ; pAux = pAux->getPRoximo()){
                        if(pAux->getPRoximo()->getInfo() == pE){
                            pAux->setProx(pAux->getPRoximo()->getPRoximo());
                            delete pAux->getPRoximo();
                            tam--;
                            break;
                        }                    
                    }
                }
            }

        }

        template<class TL>
        TL* Lista<TL>::operator[](int pos){
            if((pos > 0) || (pos < tam)){
                int i = 0;
                Elemento<TL>* pAux = pPrimeiro;
                for(i = 0;i < pos;i++){
                    pAux = pAux->getPRoximo();
                }
                return pAux->getInfo();
            }
            else{
                cerr<<"Posicao invalida"<<endl;
                return NULL;
            }
        }

    }
}