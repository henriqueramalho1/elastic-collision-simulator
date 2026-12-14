#include "stdafx.h"
#include "GerenciadorGrafico.h"

GerenciadorGrafico::GerenciadorGrafico():
#if SFML_VERSION_MAJOR >= 3
	window(sf::VideoMode(sf::Vector2u(800, 600)), "Collider"),
#else
	window(sf::VideoMode(800, 600), "Collider"),
#endif
	clock(),
	dt(0.f),
	LBolas(NULL)
{
}

GerenciadorGrafico::~GerenciadorGrafico()
{
}

void GerenciadorGrafico::restartClock()
{
	dt = clock.restart().asSeconds();
}

void GerenciadorGrafico::update()
{
	LBolas->update();
}

void GerenciadorGrafico::draw()
{
	LBolas->draw();
}

void GerenciadorGrafico::display()
{
	window.display();
}

void GerenciadorGrafico::clear()
{
	window.clear();
}

sf::RenderWindow* GerenciadorGrafico::getWindow()
{
	return &window;
}

float* GerenciadorGrafico::getDt()
{
	return &dt;
}

void GerenciadorGrafico::setListaBolas(ListaBolas* l)
{
	LBolas = l;
}
