#include "App.h"

void printIpSummary(unordered_map<string, ipSummary> hash_map, string searchIp) //Complejidad O(1)
{
	hash<string> temp; //Se usa para convertir el ip en codigo hash
	//Tambien se puede ver como el codigo hash cambia pequeños cambios, por ej. linea 1 y 2 del documento

	cout << "Direccion Ip: " << searchIp << "  |  Codigo hash: " << temp(searchIp) <<endl;
	cout << "Puerto: " << hash_map[searchIp].port << endl;
	cout << "Mes: " << hash_map[searchIp].dateMonth << endl;
	cout << "Dia: " << hash_map[searchIp].dateDay << endl;
	cout << "Hora: " << hash_map[searchIp].dateTime << endl;
	cout << "Error: " << hash_map[searchIp].error << endl;
}

void App::app()
{
	unordered_map<string, ipSummary> hash_table;
	//Debido a que la actividad pedia datos que no eran posibles de conseguir cn el documento proporcionado
	//se adapto el resumen de acuerdo al documento dado (no es lo que pedia como numero de accesos, etc...)

	ifstream fileData("bitacora.txt");
	string textLine;

	try {
		if (!fileData.is_open()) {
			throw "Falla al abrir el archivo...";
		}
	}
	catch (const char* msg)
	{
		cout << msg << endl;
	}

	while (getline(fileData, textLine)) {
		stringstream separator(textLine);

		string ip; //IP
		ipSummary info; //Resumen de datos de la IP
		
		//Este proceso sirve para guardar los datos en la ip y en la información
		getline(separator, info.dateMonth, ' ');
		getline(separator, info.dateDay, ' ');
		getline(separator, info.dateTime, ' ');
		getline(separator, ip, ':');
		getline(separator, info.port, ' ');
		getline(separator, info.error);

		hash_table[ip] = info;
	}

	cout << "Archivo de bitacora correctamente cargado..." << endl;

	while (true) //Sirve para buscar el ip usando la tabla_hash, haciendolo mas como interfaz de usuario
	{
		string searchIp;

		cout << "Ingrese la IP de la cual quiera ver su resumen (ignore el puerto): ";
		cin >> searchIp;
		cout << endl;

		//Checa que la dirección que ingresa el usuario exista en la estructura de datos
		try {
			if (hash_table.find(searchIp) == hash_table.end()) //No existe
			{
				throw "Direccion Ip no existe, intente otra...";
			}
			else //Existe
			{
				cout << "======= Resumen de la IP ======" << endl;
				printIpSummary(hash_table, searchIp);
			}
		}
		catch (const char* msg)
		{
			cout << msg << endl;
		}
	}
}
