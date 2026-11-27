#pragma once
#include <vector>
#include <map>
#include "Edge.h"
#include <iostream>

class IpGraph
{
public:
	//Atributo
	map<string, vector<string>> graphIp; //Se cambio para poder tener indices en formato string, funciona similar al vector de vectores (misma idea)
	//Metodo
	IpGraph();
	IpGraph(vector<Edge> const&);
	void printNodes();
	void printTopN(int);
};

