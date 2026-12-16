#include <iostream>
#include <string>
using namespace std;

class Figura{
	protected:
		string denominacion;
	public:
	Figura(string);
	virtual double calcularArea();
	virtual void dibujarFigura();
	void identificar();	
}; 

Figura::Figura(string d){
	denominacion=d;
}

double Figura::calcularArea(){
	return 0;
}

void Figura::dibujarFigura(){
	cout<<"No hay dibujo disponible."<<endl;
}

void Figura::identificar(){
	cout<<"Nombre: "<<denominacion<<endl;
	cout<<"Area: "<<calcularArea()<<endl;
}

class Rectangulo : public Figura{
	private:
		double base;
		double altura;
	public:
		Rectangulo(double, double);
		double calcularArea();
		void dibujarFigura();
};

Rectangulo::Rectangulo(double b, double h) : Figura("Rectangulo"){
	base=b;
	altura=h;
}

double Rectangulo::calcularArea(){
	return base*altura;
}

void Rectangulo::dibujarFigura(){
	cout<<"**********"<<endl;
	cout<<"*        *"<<endl;
	cout<<"*        *"<<" Altura = "<<altura<<endl;
	cout<<"*        *"<<endl;
	cout<<"**********"<<endl;
	cout<<"Base = "<<base<<endl;
}

class Triangulo : public Figura{
	private:
		double base;
		double altura;
	public:
		Triangulo(double, double);
		double calcularArea();
		void dibujarFigura();
};

Triangulo::Triangulo(double b, double h) : Figura("Triangulo"){
	base=b;
	altura=h;
}

double Triangulo::calcularArea(){
	return base*altura/2;
}

void Triangulo::dibujarFigura(){
	cout<<"    *    "<<endl;
	cout<<"   * *   "<<endl;
	cout<<"  *   *  "<<" Altura = "<<altura<<endl;
	cout<<" *     * "<<endl;
	cout<<"*********"<<endl;
	cout<<" Base = "<<base<<endl;
}

class Rombo : public Figura{
	private:
		double diagonalMayor;
		double diagonalMenor;
	public:
		Rombo(double, double);
		double calcularArea();
		void dibujarFigura();	
};

Rombo::Rombo(double D, double d) : Figura("Rombo"){
	diagonalMayor=D;
	diagonalMenor=d;
}

double Rombo::calcularArea(){
	return diagonalMayor*diagonalMenor/2;
}

void Rombo::dibujarFigura(){
	cout<<"    *    "<<endl;
	cout<<"  *   *  "<<endl;
	cout<<"*       *"<<" Diagonal menor = "<<diagonalMenor<<endl;
	cout<<"  *   *  "<<endl;
	cout<<"    *    "<<endl;
	cout<<"Diagonal mayor = "<<diagonalMayor<<endl;
}

int main(){
	Rectangulo r(10, 5);
	Triangulo t(6, 4);
	Rombo R(8, 6);
	r.identificar();
	r.dibujarFigura();
	cout<<endl;
	t.identificar();
	t.dibujarFigura();
	cout<<endl;
	R.identificar();
	R.dibujarFigura();
	return 0;
;}