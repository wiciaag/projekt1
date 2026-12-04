

#include <iostream>
#include<cmath>
#include<cstdlib>
using namespace std;
double infectionRate = 0.20;
double recoveryRate = 0.10;
int susceptible = 80;
int infected = 10;
int recovered = 10;
int day = 0;
int historyCount = 0;//liczy ile dni juz zapisalismy w historii zeby liczba dni wyswietlanych nie przekroczyla 100, symulacja moze dalej trwac ale sie nie zapisze
const int GROUPS = 3;
const int MAX_HISTORY_RECORDS = 100;
void showPopulation();
void SimulateNextDay();
void ChangeModelParameters();
bool checkPopulation();
void ShowSimulationHistory();
void DeleteHistory();
int maxdays = 100;
int* limit = new int[maxdays];//limit dni epidemii-101 dni od 0 do dnia 100, ale zapisalam w postaci zmiennej zeby latwiej bylo to potem sprawdzic
int status[101][3] = {};//wiersze to kolejne dni, a kolumny to: 0-podatni,1-zainfekowani,2-wykurowani
int populationHistory[MAX_HISTORY_RECORDS + 1][GROUPS] = {};//przechowuje stany z dnia i dla kazdej  grup ludzi j
int dailynewinfections[MAX_HISTORY_RECORDS] = {};
int dailynewrecoveries[MAX_HISTORY_RECORDS] = {};//przechowuja zmiany z kazdego dnia
int populationBeforeHistory[MAX_HISTORY_RECORDS][GROUPS] = {};//przechowuje stan populacji bezpośrednio przed przejściem zapisanym w
//rekordzie i
int historyDay[MAX_HISTORY_RECORDS] = {};//przechowuje rzeczywisty numer dnia symulacji i co ja mam teraz z nim zrobic tej
double infectionRateHistory[MAX_HISTORY_RECORDS] = {};
double recoveryRateHistory[MAX_HISTORY_RECORDS] = {};//prechowuja wspolczynniki uzyte w danym dniu
int main()
{
	populationHistory[0][0] = 80;
	populationHistory[0][1] = 10;
	populationHistory[0][2] = 10;
	status[0][0] = 80;//status poczatkowy jesli chodzi o liczbe ludzi chorych wykurowanych itp
	status[0][1] = 10;
	status[0][2] = 10;
	while (7) {
		showPopulation();//pokazuje update 
		int choice;
		cout << "== Epidemic Simulator ==\n1. Simulate next day\n2. Change model parameters\n3. Show simulation history\n4. Delete a history record\n5.Modify a history record\n6. Randomly simulate dates\n-1. Exit\nYour choice: ";//menu
		cin >> choice;
		switch (choice) {
		case 1:
			SimulateNextDay();
			break;
		case 2:
			ChangeModelParameters();//zmiana szybkosci epidemii
			break;
		case -1:
			break;//wyjscie z symulatora
		case 3:
			ShowSimulationHistory();//pokazuje historie symulacji
			break;
		case 4:
			DeleteHistory();//pozwala usunac dowolny dzien z historii
			break;
		case 5:
			break;
		case 6:
			break;
		default:
			cout << "Your number is not correct. Try again:/\n";
			continue;

		}
		if (checkPopulation() == false) {
			cout << "\nYour population has no right to exist anymore, sorry:( \n";
			break;
		}
		if (choice == -1) {
			break;
		}
	
		//system("cls");//czysci ekran po kazdej iteracji nie wiem czy potrzebne
	}

	
}
void showPopulation() {
	cout << "Day: " << day<<"\n";
	cout << "Susceptible: " << susceptible << "\n";
	cout << "Infected: " << infected << "\n";
	cout << "Recovered: " << recovered << "\n";
	cout << "Total: " << susceptible + infected + recovered << "\n";
}
void SimulateNextDay(){
	day++;	
	if (historyCount < MAX_HISTORY_RECORDS) {
		populationBeforeHistory[historyCount][0] = susceptible;
		populationBeforeHistory[historyCount][1] = infected;
		populationBeforeHistory[historyCount][2] = recovered;
	}
		limit[day] = day;
		int yesterdayinfected = infected;
		int newinfections = floor(yesterdayinfected * infectionRate);
		int newrecoveries = floor(yesterdayinfected * recoveryRate);
		susceptible = susceptible - newinfections;
		recovered = recovered + newrecoveries;

		infected = newinfections + yesterdayinfected;
		infected = infected - newrecoveries;
	status[day][0] = susceptible;
	status[day][1] = infected;
	status[day][2] = recovered;
	if (historyCount < MAX_HISTORY_RECORDS) {
		historyCount++;
		historyDay[historyCount] = historyCount;//probuje zrobic tak zeby dla kazdego rekordu z history count przypisac tez prawdziwy dzien
		populationHistory[historyCount][0] = susceptible;
		populationHistory[historyCount][1] = infected;
		populationHistory[historyCount][2] = recovered;
		dailynewinfections[historyCount-1] = newinfections;
		dailynewrecoveries[historyCount - 1] = newrecoveries;
		infectionRateHistory[historyCount] = infectionRate;
		recoveryRateHistory[historyCount] = recoveryRate;
	}
	else {
		cout << "WARNING! The day was simulated, but it was not added to the history.\nThe history is full. Delete a record to make a room."<<endl;
	}

	}
void ChangeModelParameters() {
	cout << "New value of infection rate(0-1): ";
	cin >> infectionRate;
	while (7) {
		if (infectionRate > 1.0 || infectionRate < 0.0) {
			cout << "That is not correct value, try again: ";
			cin >> infectionRate;
		}
		else {
			break;
		}
	}
	cout << "\n";
	cout << "New value of recovery rate(0-1): ";
	cin >> recoveryRate;
	while (7) {
		if (recoveryRate > 1.0 || recoveryRate < 0.0) {
			cout << "That is not correct value, try again: ";
			cin >> recoveryRate;
		}
		else {
			break;
		}
	}
	cout << "\n";
}
bool checkPopulation() {
	if (susceptible >= 0 && infected >= 0 && recovered >= 0 && susceptible + infected + recovered == 100) {
		return true;
	}
	else {
		return false;
	}

}
void ShowSimulationHistory() {
	int filter;
	int m = 0, n = 0, o = 0;//zmienne ktore sluza mi do sprawdzenia czy mam jakakolwiek historie do wyswietlenia
	cout << " == History Filter == \n1. Days with new infections\n2. Days with recoveries\n3. Days without any changes\n4. Show full history\nYour choice: ";
	cin>> filter;
	switch (filter) {
	case 1:
		for (int i = 1;i <= historyCount;i++) {
			
			if (dailynewinfections[i-1] > 0) {
				cout << "Day:     Susceptible:     Infected:    Recovered:    New infections:    New recoveries:    Infections rate:   Recovery rate: " << endl;
				cout << i << "        " << status[i][0] << "               " << status[i][1] << "           " << status[i][2] << "             " << dailynewinfections[i - 1] << "                  " << dailynewrecoveries[i - 1] <<"                "<<infectionRateHistory[i]<<"                "<<recoveryRateHistory[i]<< endl;
				n++;
			}
		}
		if (n == 0) {
			cout << "No data for the selected filter." << endl;
		}
		break;
	case 2:
		for (int i = 1;i <= historyCount;i++) {
			if (dailynewrecoveries[i - 1] > 0) {
				cout << "Day:     Susceptible:     Infected:    Recovered:    New infections:    New recoveries:    Infections rate:   Recovery rate: " << endl;
				cout << i << "        " << populationHistory[i][0] << "               " << populationHistory[i][1] << "           " << populationHistory[i][2] << "             " << dailynewinfections[i - 1] << "                  " << dailynewrecoveries[i - 1] << "                " << infectionRateHistory[i] << "                " << recoveryRateHistory[i] << endl;
				m++;
			}
		}
		if (m == 0) {
			cout << "No data for the selected filter." << endl;
		}
		break;
	case 3:
		for (int i = 1;i <= historyCount;i++) {
			if (dailynewinfections[i - 1] == 0 && dailynewrecoveries[i-1]==0) {
				cout << "Day:     Susceptible:     Infected:    Recovered:    New infections:    New recoveries:    Infections rate:   Recovery rate: " << endl;
				cout << i << "        " << populationHistory[i][0] << "               " << populationHistory[i][1] << "           " << populationHistory[i][2] << "             " << dailynewinfections[i - 1] << "                  " << dailynewrecoveries[i - 1] << "                " << infectionRateHistory[i] << "                " << recoveryRateHistory[i] << endl;
				o++;
			}
		}
		if (o == 0) {
			cout << "No data for the selected filter." << endl;
		}
		break;
	case 4:
		for (int i = 0;i <= historyCount;i++) {
				cout << "Day:     Susceptible:     Infected:    Recovered:    New infections:    New recoveries:    Infections rate:   Recovery rate: " << endl;
				if (i != 0) {
					cout << i << "        " << populationHistory[i][0] << "               " << populationHistory[i][1] << "           " << populationHistory[i][2] << "             " << dailynewinfections[i - 1] << "                  " << dailynewrecoveries[i - 1] << "                " << infectionRateHistory[i] << "               " << recoveryRateHistory[i] << endl;
				}
				else {
					cout << i << "        " << populationHistory[i][0] << "               " << populationHistory[i][1] << "           " << populationHistory[i] [2] << "             -                  -                 " << infectionRateHistory[i] << "                   " << recoveryRateHistory[i] << endl;
				}
		}
		break;
	default:
		cout << "Incorrect number"<<endl;
		
	}
	
}
void DeleteHistory() {
	cout << "0" << "      " << 0 << "        " << populationHistory[0][0] << "               " << populationHistory[0][1] << "           " << populationHistory[0][2] << "             -                  -                 " << infectionRateHistory[0] << "                   " << recoveryRateHistory[0] << endl;
	for (int i = 1;i <= historyCount;i++) {
		cout << "No.  Day:     Susceptible:     Infected:    Recovered:    New infections:    New recoveries:    Infections rate:   Recovery rate: " << endl;
		cout <<i<<"      "<<historyDay[i]<< "        " << populationHistory[i][0] << "               " << populationHistory[i][1] << "           " << populationHistory[i][2] << "             " << dailynewinfections[i - 1] << "                  " << dailynewrecoveries[i - 1] << "                " << infectionRateHistory[i] << "                " << recoveryRateHistory[i] << endl;
		n++;
	}
	int record;
	cout << "Choose a number of the record you want to delete (other than 0): ", cin >> record;
	while (7) {
		if (record < 0 || record > historyCount) {
			cout << "Number is out of range, try again: ", cin >> record;
			continue;
		}
		else if (record == 0) {
			cout << "No record to delete. " << endl;
			break;
		}
		else {
			break;
		}
	}
	for (int i = record;i < historyCount;i++) {
		populationHistory[i][0] = populationHistory[i+1][0];
		populationHistory[i][1] = populationHistory[i+1][1];
		populationHistory[i][2] = populationHistory[i+1][2];
		dailynewinfections[i-1] = dailynewinfections[i];
		dailynewrecoveries[i- 1] = dailynewrecoveries[i];
		infectionRateHistory[i] = infectionRateHistory[i+1];
		recoveryRateHistory[i] = recoveryRateHistory[i+1];
	}
}