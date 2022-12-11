#pragma once

#ifndef PART2_HPP
#define PART2_HPP
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <array>
#include <cmath>

namespace part2
{
	struct pair_hash {
		inline std::size_t operator()(const std::pair<int, int>& v) const {
			return v.first ^ v.second;
		}
	};
	std::unordered_set<std::pair<int, int>, pair_hash> uniquePositions;

	

	void follow(std::pair<int, int>& head, std::pair<int, int>& tail)
	{
		if (std::abs(head.first - tail.first) > 1 || std::abs(head.second - tail.second) > 1)
		{
			uniquePositions.insert(std::make_pair(tail.first, tail.second));
		}
		std::cout << "Head: " << head.first << ", " << head.second << std::endl;
	}

	void init()
	{

		std::vector<std::pair<int, int>> knotPositions;
		for(int i = 0; i < 10 ; i++)
		{
			knotPositions.push_back(std::make_pair(0, 0));
		}

		std::pair<int, int>* head = &knotPositions.front();
		std::pair<int, int>* tail = &knotPositions.back();
		std::fstream file;
		std::string line;
		file.open("input.txt");
		while (std::getline(file, line))
		{
			std::stringstream ss(line);
			ss >> line;

			if (line == "U")
			{
				head->first--;

				for (int i = knotPositions.size() - 1; i > 0; i--)
				{
					follow(knotPositions[i], knotPositions[i - 1]);
				}
			}
			else if (line == "D")
			{
				head->first++;
				for (int i = knotPositions.size() - 1; i > 0; i--)
				{
					follow(knotPositions[i], knotPositions[i - 1]);
				}
			}
			else if (line == "L")
			{
				head->second--;
				for (int i = knotPositions.size() - 1; i > 0; i--)
				{
					follow(knotPositions[i], knotPositions[i - 1]);
				}
			}
			else if (line == "R")
			{
				head->second++;
				for (int i = knotPositions.size() - 1; i > 0; i--)
				{
					follow(knotPositions[i], knotPositions[i - 1]);
				}
			}
		}
		std::cout << "Unique Positions: " << uniquePositions.size() << std::endl;
	}
	
}
#endif