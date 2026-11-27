#include "App.h"

void App::app()
{
	int choice;
	IpGraph* graph = new IpGraph();

	while (true)
	{
		try {
			cout << "MENU" << endl
				<< "1.- Leer archivo para crear grafo nuevo" << endl
				<< "2.- Todos los fan-out" << endl
				<< "3.- Top 5 fan-out" << endl
				<< "4.- Boot master" << endl
				<< "5.- Salir" << endl;

			cout << "Elige una opcion: ";
			cin >> choice;

			if (!cin) //No permite strings
			{
				cin.clear();
				cin.ignore(1000, '\n');
				throw "Utilice numeros por favor...";
			}

			cout << endl;

			switch (choice)
			{
				case 1:
				{
					// Primer parte leer el archivo que se adapto a .csv, para hacero mas sencillo de leer

					//Limpiamos el vector para evitar duplicados
					vector<Edge> dataIp;
					dataIp.clear();
					string fileName;

					cout << "Ingrese el nombre del archivo a leer: ";
					cin >> fileName;

					ifstream fileData(fileName); //4.3-1.csv
					string textLine;

					if (!fileData.is_open()) {
						throw "Falla al abrir el archivo...";
					}

					getline(fileData, textLine); // Salta la primer linea porque son los titulos de las columnas

					while (getline(fileData, textLine)) {
						stringstream separator(textLine);

						Edge data; // Se establece el edge para armar el vector y pasarlo al grafo

						string src;
						string dest;
						string trash;

						getline(separator, src, ','); //guardamos origen

						//Comas basura

						getline(separator, trash, ',');
						getline(separator, trash, ',');

						getline(separator, dest, ','); //guardamos destino

						data.src = src;
						data.dest = dest;

						dataIp.push_back(data);
					}

					//Termina de leer el archivo y creamos el grafo
					delete graph;
					graph = new IpGraph(dataIp);
					cout << "Grafo creado correctamente..." << endl;
					break;
				}
				case 2:
				{
					cout << "ORIGEN         | DESTINO" << endl;
					graph->printNodes();
					break;
				}
				case 3:
				{
					cout << "TOP 5 direcciones IP con mayor fan-out:" << endl;
					graph->printTopN(5);
					break;
				}
				case 4:
				{
					cout << "Boot master:" << endl;
					graph->printTopN(1);
					break;
				}
				case 5:
				{
					delete graph;
					return;
				}
				default:
				{
					throw "Opcion invalida...";
					break;
				}
			}
		}
		catch (const char* msg)
		{
			cout << msg << endl;
		}
	}
}