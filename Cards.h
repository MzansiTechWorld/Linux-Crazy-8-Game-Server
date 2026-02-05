#pragma once
#include "Card.h"

class Ace : public Card
{
public:
	Ace(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Two : public Card
{
public:
	Two(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Three : public Card
{
public:
	Three(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Four : public Card
{
public:
	Four(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Five : public Card
{
public:
	Five(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Six : public Card
{
public:
	Six(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Seven : public Card
{
public:
	Seven(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Eight : public Card
{
public:
	Eight(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Nine : public Card
{
public:
	Nine(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Ten : public Card
{
public:
	Ten(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Jack : public Card
{
public:
	Jack(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class Queen : public Card
{
public:
	Queen(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};

class King : public Card
{
public:
	King(Type type);
	void setName(std::string cn) override;
	std::string getName() override;
private:
	std::string name;
};