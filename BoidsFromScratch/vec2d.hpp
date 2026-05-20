#pragma once

#include <concepts>
#include <utility>
#include <tuple>
#include <cstddef>

template <typename T> requires(
	std::integral<T> || std::floating_point<T>
)
class vec2d
{
public:
	
	constexpr vec2d() noexcept
		: m_x(0), m_y(0)
	{
	}

	constexpr vec2d(T x, T y) noexcept
		: m_x{ x }, m_y{ y }
	{
	}

	constexpr auto& operator+=(vec2d<T> other)
	{
		m_x += other.m_x;
		m_y += other.m_y;
		return *this;
	}

	constexpr auto& operator-=(vec2d<T> other)
	{
		m_x -= other.m_x;
		m_y -= other.m_y;
		return *this;
	}

	constexpr auto& operator*=(T multiplier)
	{
		m_x *= multiplier;
		m_y *= multiplier;
		return *this;
	}

	constexpr auto& operator/=(T divisor)
	{
		m_x /= divisor;
		m_y /= divisor;
		return *this;
	}

	constexpr T squared_distance(vec2d<T> other)
		const
	{
		return (other.m_x - m_x) * (other.m_x - m_x)
			+ (other.m_y - m_y) * (other.m_y - m_y);
	}

private:

	template <std::size_t Index>
	friend constexpr auto& get(vec2d<T>& vec)
	{
		if constexpr (Index == 0)
			return vec.m_x;
		else if constexpr (Index == 1)
			return vec.m_y;
	}

	template <std::size_t Index>
	friend constexpr auto& get(const vec2d<T>& vec)
	{
		if constexpr (Index == 0)
			return vec.m_x;
		else if constexpr (Index == 1)
			return vec.m_y;
	}

	template <std::size_t Index>
	friend constexpr auto&& get(vec2d<T>&& vec)
	{
		if constexpr (Index == 0)
			return std::move(vec.m_x);
		else if constexpr (Index == 1)
			return std::move(vec.m_y);
	}

	T m_x, m_y;
};

template <typename T>
struct std::tuple_size<vec2d<T>>
	: std::integral_constant<std::size_t, 2>
{
};

template <typename T>
struct std::tuple_element<0, vec2d<T>>
{
	using type = T;
};

template <typename T>
struct std::tuple_element<1, vec2d<T>>
{
	using type = T;
};

template <typename T>
constexpr vec2d<T> operator+(
	vec2d<T> lArg, vec2d<T> rArg
)
{
	return lArg += rArg;
}

template <typename T>
constexpr vec2d<T> operator-(
	vec2d<T> lArg, vec2d<T> rArg
)
{
	return lArg += rArg;
}

template <typename T>
constexpr vec2d<T> operator/(
	vec2d<T> vec, T divisor
)
{
	return vec /= divisor;
}

template <typename T>
constexpr vec2d<T> operator*(
	vec2d<T> vec, T multiplier
)
{
	return vec *= multiplier;
}

template <typename T>
constexpr vec2d<T> operator*(
	T multiplier, vec2d<T> vec
)
{
	return vec *= multiplier;
}