#pragma once
#include <vector>
#include <algorithm>
#include <iostream>
#include <fstream>


using namespace std;

class Tower /// Trida obsahujici dve struktury, dva vektory a promenne typu int. Dale obsahuje konstruktor a metody starajici se o spocitani nejvyssi mozne veze z dat ze vstupniho souboru.
{
	
	private:

		struct Block /// Vnorena struktura Block obsahuje delky hran (h,w,l) kostky tzn. kdyz je kostka "na vysku" + delky hran po natoceni tzn "na lezato" a "na bok" ( hToRight, wToRight, lToRight a hToLeft, wToLeft, lToLeft)
		{
			int h;
			int w;
			int l;

			int hToRight;
			int wToRight;
			int lToRight;

			int hToLeft;
			int wToLeft;
			int lToLeft;
		};
		struct SmallBlock /// Tuto vnorenou strukturu vyuzivame pouze pro ukladani vysledku. Proto na rozdil od strukt. Block ma pouze tri promenne typu int.
		{
			int h;
			int w;
			int l;
		};
	
		vector<Block> blocks; /**< Vektor typu Block, je pouzivan pro ulezeni vsech kostek ze vstupniho souboru. Nasledne je prohledavan pomoci metod DataFromFile(), TheBiggestArea() a Solution(), coz zajisti nalezeni vysledku. */
		vector<SmallBlock> smallBlocks; /**<  */
		int lengthOfFile; /**< V teto promenne je ulozeno prvni cislo vstupniho souboru, coz znamena pocet kostek v souboru. */
		int maxA; /**< V teto promenne je ulozena nejdelsi hrana 'h'  */
		int maxB; /**< V teto promenne je ulozena nejdelsi hrana 'w' */
		int maxC; /**< V teto promenne je ulozena nejdelsi hrana 'l' */
		int tempMaxA; /**< V teto promenne je ulozena DOCASNA nejdelsi hrana 'h' */
		int tempMaxB; /**< V teto promenne je ulozena DOCASNA nejdelsi hrana 'w' */
		int tempMaxC; /**< V teto promenne je ulozena DOCASNA nejdelsi hrana 'l' */
		int sum; /**< V teto promenne je ulozena suma rozdilu hran. To je: (hrana 'h' predchozi kostky - hrana 'h' aktualni kostky) +  (hrana 'w' predchozi kostky - hrana 'w' aktualni kostky)*/
		int tempDifA; /**< V teto promenne je ulozen DOCASNY rozdil predchozi hrany 'h' (ktera jiz je ulozena ve vysledku) a aktualni hrany 'h' (kterou prave uvazujeme)*/
		int tempDifB; /**< V teto promenne je ulozen DOCASNY rozdil predchozi hrany 'w' (ktera jiz je ulozena ve vysledku) a aktualni hrany 'w' (kterou prave uvazujeme) */
		int tempSum; /**< V teto promenne je ulozena DOCASNA suma rozdilu hran. To je: (hrana 'h' predchozi kostky - hrana 'h' aktualni kostky) +  (hrana 'w' predchozi kostky - hrana 'w' aktualni kostky) */

		void AddBlock(int _h, int _w, int _l);
		void DataFromFile(char* name);
		void TheBiggestArea();

	public:

		Tower(char* name);

		void Solution();
		void PrintAnswer();
		


};

