/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsuguiur <fsuguiur@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 09:39:31 by fsuguiur          #+#    #+#             */
/*   Updated: 2026/04/14 15:58:22 by fsuguiur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"
#include <iostream>
#include <cmath>

Fixed::Fixed()
{
	std::cout << "Default constructor called" << std::endl;
	_rawBits = 0;
}

Fixed::Fixed(const Fixed& other)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed::Fixed(const int value)
{
	std::cout << "Int constructor called" << std::endl;
	_rawBits = value << _fractionalBits;
}

Fixed::Fixed(const float value)
{
	std::cout << "Float constructor called" << std::endl;
	_rawBits = roundf(value * (1 << _fractionalBits));
}

Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_rawBits = other.getRawBits();
	return *this;
}

Fixed::~Fixed()
{
	std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return _rawBits;
}

void Fixed::setRawBits(int const raw)
{
	_rawBits = raw;
}

float Fixed::toFloat(void) const
{
	return ((float)_rawBits / (1 << _fractionalBits));
}

int Fixed::toInt(void) const
{
	return (_rawBits >> _fractionalBits);
}

bool Fixed::operator>(const Fixed& other) const
{
	return (_rawBits > other._rawBits);
}

bool Fixed::operator<(const Fixed& other) const
{
	return (_rawBits < other._rawBits);
}

bool Fixed::operator>=(const Fixed& other) const
{
	return (_rawBits >= other._rawBits);
}

bool Fixed::operator<=(const Fixed& other) const
{
	return (_rawBits <= other._rawBits);
}

bool Fixed::operator==(const Fixed& other) const
{
	return (_rawBits == other._rawBits);
}

bool Fixed::operator!=(const Fixed& other) const
{
	return (_rawBits != other._rawBits);
}

Fixed Fixed::operator+(const Fixed& other) const
{
	Fixed	result;

	result.setRawBits(_rawBits + other._rawBits);
	return (result);
}

Fixed Fixed::operator-(const Fixed& other) const
{
	Fixed	result;

	result.setRawBits(_rawBits - other._rawBits);
	return (result);
}

Fixed Fixed::operator*(const Fixed& other) const
{
	Fixed	result;
	long	raw;

	raw = (long)_rawBits * (long)other._rawBits;
	result.setRawBits((int)(raw >> _fractionalBits));
	return (result);
}

Fixed Fixed::operator/(const Fixed& other) const
{
	Fixed	result;
	long	raw;

	raw = ((long)_rawBits << _fractionalBits) / other._rawBits;
	result.setRawBits((int)raw);
	return (result);
}

Fixed& Fixed::operator++()
{
	++_rawBits;
	return (*this);
}

Fixed Fixed::operator++(int)
{
	Fixed	temp(*this);

	_rawBits++;
	return (temp);
}

Fixed& Fixed::operator--()
{
	--_rawBits;
	return (*this);
}

Fixed Fixed::operator--(int)
{
	Fixed	temp(*this);

	_rawBits--;
	return (temp);
}

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
	if (a < b)
		return (a);
	return (b);
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
	if (a < b)
		return (a);
	return (b);
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
	if (a > b)
		return (a);
	return (b);
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
	if (a > b)
		return (a);
	return (b);
}

std::ostream& operator<<(std::ostream& os, const Fixed& fixed)
{
	os << fixed.toFloat();
	return (os);
}