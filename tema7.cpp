#include<iostream>
#include<string>

using namespace std;

class Melodie
{
private:
	int durataSecunde = 0;

public:
	Melodie(){}

		Melodie(int durataSecunde)
	{
			this->durataSecunde = durataSecunde;
	}

		int getDurata()
		{
			return this->durataSecunde;
		}
};

class Playlist
{
private:
	Melodie* melodii;
	int nrMelodii;
	string numePlaylist;

public:

	Playlist(int nrM, string nume, int* durate)
	{
		this->nrMelodii = nrM;
		this->numePlaylist = nume;
		this->melodii = new Melodie[nrM];
		for (int i = 0;i < nrM;i++)
		{
			this->melodii[i] = Melodie(durate[i]);
		}
	}

	Melodie& operator[](int index)
	{
		if (index >= 0 and index < this->nrMelodii)
		{
			return this->melodii[index];
		}
		else
		{
			throw "Index-ul melodiei nu este in interval!";
		}
	}

	string getNumePlaylist()
	{
		return this->numePlaylist;
	}


	Playlist(const Playlist& p)
	{
		this->nrMelodii = p.nrMelodii;
		this->numePlaylist = p.numePlaylist;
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


	~Playlist()
	{
		if (this->melodii != nullptr)
		{
			delete[] this->melodii;
		}
	}


};

int main()
{
	int* durate = new int[3] {231, 378, 194};
	Playlist p1(3, "Study Mix", durate);

	cout << "Durata primei melodii din " << p1.getNumePlaylist() << " este de " << p1[0].getDurata() << " secunde." << endl;

	delete[] durate;

	Playlist p2 = p1;

	cout << "Durata melodia trei din " << p2.getNumePlaylist() << " este de " << p2[2].getDurata() << " secunde." << endl;
	return 0;
}