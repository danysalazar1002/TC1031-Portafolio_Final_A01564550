#include "IpGraph.h"

IpGraph::IpGraph() //Constructor vacio | Complejidad O(1)
{
	graphIp = {};
}

IpGraph::IpGraph(vector<Edge> const& edges) //Complejidad O(n)
{
	for (auto& edge : edges) //ya muy utilizado en lenguajes como Python, Ruby, C# entre otros
	{
		graphIp[edge.src].push_back(edge.dest);
	}
}

void IpGraph::printNodes() //Complejidad O(n)
{
	for (auto& ip : graphIp) // Imprime origenes y sus fanouts
	{
		cout << ip.first << " : " << ip.second.size() << endl;
	}
}

void IpGraph::printTopN(int n) //Complejidad O(n)
{
	vector<vector<string>> fanOuts(graphIp.size()); //Sirve para guardar varios strings en un indice (el indice es el fan-out)

	for (auto& ip : graphIp)
	{
		fanOuts[ip.second.size()].push_back(ip.first); //Agregamos al indice, en este caso probablemete no haya varios vectores
	}

	int count = 0;

	while (count < n) //el count controla ambos ciclos
	{
		if (!fanOuts.back().empty())
		{
			for (auto& ip : fanOuts.back())
			{
				if (count < n)
				{
					cout << ip << " : " << fanOuts.size() - 1 << endl;
					count++;
				}
			}
		}
		fanOuts.pop_back();
	}
}
