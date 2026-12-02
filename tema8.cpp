#include<iostream>
#include<string>

using namespace std;

class Student
{
private:
	string nume;
	int energie;
	int stres;
	int oreSomn;
	int cunostintePOO;

public:

	Student(string nume)
	{
		this->nume = nume;
		this->energie = 90;
		this->stres = 0;
		this->oreSomn = 8;
		this->cunostintePOO = 50;
	}

	void scrieCod()
	{
		this->cunostintePOO += 10;
		this->energie -= 15;
	}

	void beaCafea()
	{
		this->energie += 20;
		this->stres += 5;
	}

	void doarme(int ore)
	{
		this->oreSomn = ore;
		this->energie = 100;
		this->stres = 10;
	}

	void faceTeme()
	{
		this->cunostintePOO += 5;
		this->energie -= 10;
	}

	void citeste()
	{
		this->stres -= 15;
	}

	void vineSesiune()
	{
		cout << " Mai e putin pana la sesiune!!!" << endl;
		this->stres += 50;
		beaCafea();
		faceTeme();
	}

	void terminatProiect()
	{
		cout << " Proiectul a fost trimis!" << endl;
		this->stres = 0;
		doarme(9);
	}

	void stareStudent()
	{
		cout << " Student: " << nume << " Nivel energie: " << energie << "%" << " Nivel stres: " << stres << "%" << " Cunostinte POO: " << cunostintePOO << endl;
		cout << endl << "-----------------------------------------" << endl;
	}
};


class Melodie
{
private:
	string titlu = "Necunoscut";
	int durataSecunde = 0;
	int nrAscultari = 0;

public:

	Melodie(){}

	Melodie(string titlu, int durataSecunde)
	{
		this->titlu = titlu;
		this->durataSecunde = durataSecunde;
		this->nrAscultari = 0;
	}
	
	void redare()
	{
		this->nrAscultari++;
		cout << " Se reda: " << this->titlu << " (" << this->durataSecunde << "s)" << endl;


	}

	string getTitlu()
	{
		return this->titlu;
	}

	int getDurata()
	{
		return this->durataSecunde;
	}
};

class Playlist
{
private:
	string numePlaylist;
	bool estePublic;
	Melodie* melodii;
	int nrMelodii;

public:

	Playlist(string nume, bool estePublic, int nrM, Melodie* listaMelodii)
	{
		this->numePlaylist = nume;
		this->estePublic = estePublic;
		this-> nrMelodii = nrM;

		if (nrM > 0 and listaMelodii != nullptr)
		{
			this->melodii = new Melodie[nrM];
			for (int i = 0;i < nrM;i++)
			{
				this->melodii[i] = listaMelodii[i];
			}
		}
		else
		{
			this->melodii = nullptr;
			this->nrMelodii = 0;
		}
	}

	Playlist(const Playlist& p)
	{
		this->numePlaylist = p.numePlaylist;
		this->estePublic = p.estePublic;
		this->nrMelodii = p.nrMelodii;

		if (p.melodii != nullptr)
		{
			this->melodii = new Melodie[p.nrMelodii];
			for (int i = 0;i < p.nrMelodii;i++)
			{
				this->melodii[i] = p.melodii[i];
			}
		}
		else
		{
			this->melodii = nullptr;
		}
	}

	int durataTotala()
	{
		int total = 0;
		for (int i = 0;i < this->nrMelodii;i++)
		{
			total = total + this->melodii[i].getDurata();

		}
		return total;
	}

	void arataPlaylist()
	{
		
	cout << "Playlist: " << this->numePlaylist << " (" << (this->estePublic ? "public" : "privat") << ")" << endl;

	for (int i = 0;i < this->nrMelodii;i++)
	{
		cout << "  " << i + 1 << ". " << this->melodii[i].getTitlu() << " - " << this->melodii[i].getDurata() << "s" << endl;

	}

	}

	string getNume()
	{
		return this->numePlaylist;

	}

	~Playlist()
	{
		if (this->melodii != nullptr)
		{
			delete[] this->melodii;
		}
	}
};

class Utilizator
{
private:
	string username;
	string email;
	bool estePremium;

public:
	Utilizator(string usernume, string email, bool estePremium)
	{
		this->username = username;
		this->email = email;
		this->estePremium = estePremium;
	}

	void tipAbonament(bool statusPremium)
	{
		this->estePremium = statusPremium;
		cout << this->username << " are acum cont " << (this->estePremium ? " Premium" : "Free") << endl;

	}

	void ascultaMelodie(Melodie& m)
	{
		cout << "[" << this->username << "] ";
		m.redare();
	}
};


int main()
{
	Student S1("Alexandra");
	S1.stareStudent();

	S1.vineSesiune();
	S1.stareStudent();

	S1.terminatProiect();
	S1.stareStudent();

	Melodie m1("Enjoy the Silence", 350);
	Melodie m2("World in My Eyes", 400);
	Melodie* vectorMelodii = new Melodie[2]{ m1,m2 };

	Playlist p1("Liked Songs", true, 2, vectorMelodii);
	delete[] vectorMelodii;

	p1.arataPlaylist();
	cout << " Cat tine playlist-ul: " << p1.durataTotala() << " secunde" << endl;

	Utilizator user("Alexandra", "aallee@email.com", false);
	user.tipAbonament(true);
	user.ascultaMelodie(m1);

	Playlist p2 = p1;

	return 0;
}