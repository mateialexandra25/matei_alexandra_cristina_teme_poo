#include <iostream>
#include<fstream>
#include<string>

using namespace std;

class Carte
{
private:
	string titlu = "Necunoscut";
	char* autor = nullptr;
	int nrPagini = 0;
	bool esteDisponibila = true;

public:

	Carte(){}

	Carte(string titlu, const char* autor, int nrPagini, bool esteDisponibila)
	{
		this->titlu = titlu;
		this->nrPagini = nrPagini;
		this->esteDisponibila = esteDisponibila;
		if (autor != nullptr)
		{
			this->autor = new char[strlen(autor) + 1];
			strcpy_s(this->autor, strlen(autor) + 1, autor);
		}
		
	}

	~Carte()
	{
		if (this->autor != nullptr)
		{
			delete[] this->autor;
		}
	}

	Carte(const Carte& c)
	{
		this->titlu = c.titlu;
		this->nrPagini = c.nrPagini;
		this->esteDisponibila = c.esteDisponibila;
		if (c.autor != nullptr)
		{
			this->autor = new char[strlen(c.autor) + 1];
			strcpy_s(this->autor, strlen(c.autor) + 1, c.autor);
		}
		else
		{
			this->autor = nullptr;
		}
	}

	friend void operator<<(ostream& out, Carte c)
	{
		out << endl << "Titlu " << c.titlu;
		out << endl << "Nr. pagini " << c.nrPagini;
		out << endl << (c.esteDisponibila ? "Este disponibila" : "Nu este disponibila");
		out << endl << (c.autor != nullptr ? "Autor " + string(c.autor) : "Autor necunoscut");
		out << endl;
	}

	friend void operator<<(fstream& outFile, Carte c)
	{
		outFile << c.titlu << endl;
		outFile << c.nrPagini << endl;
		outFile << c.esteDisponibila << endl;
		outFile << (c.autor != nullptr ? c.autor : "Necunoscut") << endl;
	}

	friend void operator>>(ifstream& inFile, Carte& c)
	{
		inFile >> c.titlu;
		inFile >> c.nrPagini;
		inFile >> c.esteDisponibila;

		if (c.autor != nullptr)
		{
			delete[] c.autor;
			c.autor = nullptr;

		}

		char buffer[50];
		inFile >> buffer;

		c.autor = new char[strlen(buffer) + 1];
		strcpy_s(c.autor, strlen(buffer) + 1, buffer);

	}


};

int main()
{
	Carte c1("Ion", "LiviuRebreanu", 480, true);

	fstream fileStream("Carte.txt", ios::out);
	fileStream << c1;
	fileStream.close();

	Carte c2;
	cout << "Inainte de citire din fisier";
	cout << c2;

	ifstream inputFileStream("Carte.txt", ios::in);
	inputFileStream >> c2;
	inputFileStream.close();

	cout << "Dupa citire din fisier";
	cout << c2;

	return 0;
}