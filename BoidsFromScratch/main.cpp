#include <iostream>
#include <random>
#include <vector>
#include <stop_token>
#include <thread>
#include <cstddef>
#include <cmath>
#define NOMINMAX
#include <Windows.h>
#include "vec2d.hpp"

struct Boid
{
	vec2d<double> m_position, m_velocity;
};

int main()
{
	constexpr int rows = 90,
				  columns = 40;
	constexpr double initSpeed = 0.5,
					 maxSpeed = 1.5,
					 separationRadius = 2,
					 separationWeight = 1.5,
					 alignmentWeight = 1,
					 cohesionWeight = 0.8;

	std::random_device rd;
	std::uniform_real_distribution<double>
		xDist(0, columns - 1),
		yDist(0, rows - 1),
		angleDist(0, 6.28);

	std::vector<Boid> boids(25);
	for (Boid& boidRef : boids)
	{
		boidRef.m_position
			= { xDist(rd), yDist(rd) };

		boidRef.m_velocity = {
			std::cos(angleDist(rd)) * initSpeed,
			std::sin(angleDist(rd)) * initSpeed
		};
	}

	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO info;
	GetConsoleCursorInfo(h, &info);
	info.bVisible = false;
	SetConsoleCursorInfo(h, &info);

	auto displayCharAt = [&h](
		int row, int col, char c
		) {
			COORD pos{
				.X = static_cast<SHORT>(col),
				.Y = static_cast<SHORT>(row)
			};

			SetConsoleCursorPosition(h, pos);
			std::cout << c;
		};

	std::jthread display{ [&](std::stop_token st) {
		char grid[rows][columns];

		for (int row = 0; row < rows; ++row)
			for (int col = 0; col < columns; ++col)
				grid[row][col] = ' ';

		while (!st.stop_requested())
		{
			for (const Boid& boid : boids)
			{
				const auto [x, y] = boid.m_position;
				const int row = static_cast<int>(y),
						  col = static_cast<int>(x);
				grid[row][col] = 'o';
			}

			for (int row = 0; row < rows; ++row)
				for (int col = 0; col < columns; ++col)
				{
					displayCharAt(row, col, grid[row][col]);
					grid[row][col] = ' ';
				}

			for (std::size_t i = 0; i < boids.size(); ++i)
			{
				auto& [xRef, yRef] = boids[i].m_position;

				vec2d<double>
					separationSum(0, 0),
					alignmentSum(0, 0),
					cohesionSum(0, 0);

				int nearbyNeighbors = 0,
					distantNeighbors = 0;

				for (std::size_t i2 = 0; i2 < boids.size(); ++i2)
					if (i != i2)
					{
						const auto [x2, y2] = boids[i2].m_position;
						const double distance = std::sqrt(
							(x2 - xRef) * (x2 - xRef)
							+ (y2 - yRef) * (y2 - yRef)
						);

						if (distance < separationRadius)
						{
							separationSum += {xRef - x2, yRef - y2};
							++nearbyNeighbors;
						}
						else
						{
							alignmentSum += boids[i2].m_velocity;
							cohesionSum += boids[i2].m_position;
							++distantNeighbors;
						}
					}

				vec2d<double> separationForce{ separationSum },
							  alignmentForce{ alignmentSum },
							  cohesionForce{ cohesionSum };

				if (nearbyNeighbors > 0)
					separationForce /= nearbyNeighbors;

				if (distantNeighbors > 0)
				{
					alignmentForce /= distantNeighbors;
					cohesionForce /= distantNeighbors;
					cohesionForce -= boids[i].m_position;
				}

				const vec2d<double> acceleration
					= separationForce * separationWeight
					+ alignmentForce * alignmentWeight
					+ cohesionForce * cohesionWeight;

				boids[i].m_velocity += acceleration;

				auto& [vxRef, vyRef] = boids[i].m_velocity;
				const double magnitude = std::sqrt(
					vxRef * vxRef + vyRef * vyRef
				);

				if (magnitude > maxSpeed)
				{
					vxRef = (vxRef / magnitude) * maxSpeed;
					vyRef = (vyRef / magnitude) * maxSpeed;
				}

				boids[i].m_position += boids[i].m_velocity;

				while ((xRef < 0) || (xRef >= columns)
					|| (yRef < 0) || (yRef >= rows))
				{
					if (xRef < 0)
						xRef += columns - 1;

					if (xRef >= columns)
						xRef -= columns - 1;

					if (yRef < 0)
						yRef += rows - 1;

					if (yRef >= rows)
						yRef -= rows - 1;
				}
			}
		}
	} };
	std::cin.get();
}