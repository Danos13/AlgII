#include "Tower.h"
#include <vector>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

/// Konstruktor
/// 
/// zavolani funkce DataFromFile(char* name)
/// inicijalizece promennych
/// @param vstupni soubor
Tower::Tower(char* name)
{
	
	this->DataFromFile(name);
	this->maxA = this->blocks[0].h;
	this->maxB = this->blocks[0].w;
	this->maxC = this->blocks[0].l;
	this->tempMaxA = 0;
	this->tempMaxB = 0;
	this->tempMaxC = 0;
	
}

/// Funkce pridavajici Block (kostku) do vektoru this->blocks
/// 
/// vytvoreni promenne typu Block
/// inicijalizece promennych
/// pridani blocku do vektoru  this->blocks
/// @param delky hran h,w,l
void Tower::AddBlock(int _h, int _w, int _l)
{
	Block block;

	block.h = _h;
	block.w = _w;
	block.l = _l;

	block.hToRight = _l;
	block.wToRight = _h;
	block.lToRight = _w;

	block.hToLeft = _w;
	block.wToLeft = _l;
	block.lToLeft = _h;

	this->blocks.push_back(block);
}

/// Funkce pracujici (nacitajici) data ze vstupniho souboru
/// 
/// otevreni souboru, kontrola zda soubor existuje (zda je spravne zadana cesta k souboru)
/// prvni cislo v souboru je ulozeno do promenne this->lengthOfFile, ktera znamena pocet kostek v souboru i pocet nasledujicich radku
/// dale je soubor prochazen pomoci cyklu a cisla na jednom radku jsou pridvana vektoru pomoci funkce AddBlock()
/// nakonec je soubor zavren
/// @param vstupni soubor
void Tower::DataFromFile(char* name)
{
	fstream file;
	file.open(name);
	if (!file)
	{
		cout << "Soubor nelze otevrit! Zkontrolujte zda je spravne zadan nazev textoveho souboru.";
		exit(1);
	}

	int a,b,c;
	file >> this->lengthOfFile;

	for (int i = 1; i <= this->lengthOfFile; i++)
	{
		file >> a;
		file >> b;
		file >> c;
	
		this->AddBlock(a, b, c);
	}

	file.close();

}

/// Funkce ktera zjisti ktera kostka ma nejvetsi plochu (dve hrany) a nakonec ji ulozi do vysledneho vektoru
/// 
/// vektor blocks(ve kterem jsou ulozeny vsechny kostky ze vstupniho souboru) je prochazen cyklem
/// vsechny tri podminky overuji vlastne totez akorat pro kostku pootocenou vzdy o 90°.
/// podmikny overuji zda hrana h a zaroven hrna w aktualni kostky je vetsi nez hrany ulozeny v promennych maxA a maxB
/// pokud ano, josu vsechny tri hrany ulozeny jako maximalni hrany (kostka s nejvetsi plochou). Posledni hrana l tedy hrana vysky nemusi byt nejvetsi.
/// po ukonceni cyklu je vytvorena promenna answer typu SmallBlocks a je pridana na zacatek vektoru smallBlocks, ktery uklada vysledek tzn nejvyssi moznou vez z kostek
void Tower::TheBiggestArea()
{

	for (int i = 0; i < this->blocks.size(); i++)
	{
		if (this->maxA < this->blocks[i].h && this->maxB < this->blocks[i].w)
		{
			this->maxA = this->blocks[i].h;
			this->maxB = this->blocks[i].w;
			this->maxC = this->blocks[i].l;
		}

		if (this->maxA < this->blocks[i].lToRight && this->maxB < this->blocks[i].hToRight)
		{
			this->maxA = this->blocks[i].lToRight;
			this->maxB = this->blocks[i].hToRight;
			this->maxC = this->blocks[i].wToRight;
		}

		if (this->maxA < this->blocks[i].wToLeft && this->maxB < this->blocks[i].lToLeft)
		{
			this->maxA = this->blocks[i].wToLeft;
			this->maxB = this->blocks[i].lToLeft;
			this->maxC = this->blocks[i].hToLeft;
		}
	}

		SmallBlock answer;
		answer.h = maxA;
		answer.w = maxB;
		answer.l = maxC;

		this->smallBlocks.push_back(answer);
	
}

/// Funkce, ktera hleda dalsi nejvetsi kostku, splnujici body zadani.
/// 
/// funguje na podobnem principu jak funkce TheBiggestArea()
/// vektor blocks(ve kterem jsou ulozeny vsechny kostky ze vstupniho souboru) je prochazen cyklem for
/// cyklus for je vnoren do cyklu while, kde je podminkou, ze se ukonci, pokud do vektoru s vysledky jiz nebyla pridana dalsi kostka (promenna change)
/// promenna sum, ve ktere je ulozena hodnota rozdilu dvou prvnich hran kostky aktualni a kostky predchozi, je zde inicijalizovana na nejvetsi moznou hodnotu prom. typu int. To znamena nejvetsi mozna hodnota, kdy je reseni spustitelne.
/// Toto reseni inicijalizace prom. sum je tak trochu "prasacke". Je moznost to predelat, aby ve funkci TheBiggestArea() byl nalezen i nejvetsi mozny rozdil dvou hran (nejvetsi a nejmensi kostky) a promenna by byla inicijalizovana na tuto hodnotu.
/// vsechny tri podminky v cyklu for overuji vlastne totez akorat pro kostku pootocenou vzdy o 90°.
/// podmikny overuji zda hrana MaxA a zaroven MaxB jsou ostre vetsi (podle zadani) nez prvni dve hrany aktualni kostky. Pokud ano tak pote je overeno zda soucet rozdilu prvnich dvou hran kostky predchozi a kostky aktualni je mensi nez soucet rozdilu v prom. sum
/// pokud taky ano, tak jako docasne maxima hran(tempMax) jsou nastaveny hrany aktualni kostky. Hodnota promenne change je zmenena a tim je potvrzeno, ze v ramci cyklu doslo ke zmene.
/// po ukonceni cyklù, je overena podminka, zda doslo k nejake zmene. Je to z toho duvodu, aby posledni kostka nebyla ve vysledku 2x. Pokud doslo ke zmene, tak jsou prepsany promenne Max 
/// na hodnoty pormennych tempMax. Ty jsou nasledne zapsany do prom. answer a ta je ulozena do vysledneho vektoru. A opet je zde nastavena prom. sum na nejvyssi moznou hodnotu. 
void Tower::Solution()
{
	this->TheBiggestArea();

	this->sum = 2147483647; 
	bool change = true;
	SmallBlock answer;

	while (change)
	{
		change = false;
		for (int i = 0; i < this->blocks.size(); i++)
		{
			
			this->tempDifA = this->maxA - this->blocks[i].h;
			this->tempDifB = this->maxB - this->blocks[i].w;
			this->tempSum = this->tempDifA + this->tempDifB;
			if ((this->maxA > this->blocks[i].h && this->maxB > this->blocks[i].w ) && this->tempSum < this->sum)
			{
				this->tempMaxA = this->blocks[i].h;
				this->tempMaxB = this->blocks[i].w;
				this->tempMaxC = this->blocks[i].l;
				this->sum = this->tempSum;
				change = true;
			}

			this->tempDifA = this->maxA - this->blocks[i].lToRight;
			this->tempDifB = this->maxB - this->blocks[i].hToRight;
			this->tempSum = this->tempDifA + this->tempDifB;
			if ((this->maxA > this->blocks[i].lToRight && this->maxB > this->blocks[i].hToRight) && this->tempSum < this->sum)
			{
				this->tempMaxA = this->blocks[i].lToRight;
				this->tempMaxB = this->blocks[i].hToRight;
				this->tempMaxC = this->blocks[i].wToRight;
				this->sum = this->tempSum;
				change = true;
			}

			this->tempDifA = this->maxA - this->blocks[i].wToLeft;
			this->tempDifB = this->maxB - this->blocks[i].lToLeft;
			this->tempSum = this->tempDifA + this->tempDifB;
			if ((this->maxA > this->blocks[i].wToLeft && this->maxB > this->blocks[i].lToLeft) && this->tempSum < this->sum)
			{
				this->tempMaxA = this->blocks[i].wToLeft;
				this->tempMaxB = this->blocks[i].lToLeft;
				this->tempMaxC = this->blocks[i].hToLeft;
				this->sum = this->tempSum;
				change = true;
			}
		}

		if (change)
		{
			this->maxA = this->tempMaxA;
			this->maxB = this->tempMaxB;
			this->maxC = this->tempMaxC;

			answer.h = this->maxA;
			answer.w = this->maxB;
			answer.l = this->maxC;

			this->sum = 2147483647;

			this->smallBlocks.push_back(answer);
		}
	}
}

/// Funkce pro vypis vysledku
///
/// v cyklu prochazi vysledny vektor smallBlocks a vypisuje kostky od nejvetsi po nejmensi, tak jak jsou ve vektoru ulozeny
void Tower::PrintAnswer()
{
	cout << "Nejvyssi mozna vez : " << endl;

	for (int i = 0; i < this->smallBlocks.size(); i++)
	{
		cout << this->smallBlocks[i].h << " x " << this->smallBlocks[i].w << " x " << this->smallBlocks[i].l << endl;
	}
}



