#include "stdafx.h"
#include "GerenciadorEventos.h"

#if SFML_VERSION_MAJOR >= 3
#include <optional>
#endif

GerenciadorEventos::GerenciadorEventos(sf::RenderWindow* w, float* dtime):
	window(w),
	dt(dtime),
	cooldown(0.f),
	LBolas(NULL)
{
}

GerenciadorEventos::~GerenciadorEventos()
{
	window = NULL;
}

void GerenciadorEventos::verificarEvento()
{
	cooldown += *dt;

	// On X11, reading a single event leaves mouse motion ahead of the
	// close event, so the window never closes. Drain the whole queue.
#if SFML_VERSION_MAJOR >= 3
	while (const std::optional event = window->pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			window->close();
		}
	}

	const auto botaoEsquerdo = sf::Mouse::Button::Left;
	const auto botaoDireito = sf::Mouse::Button::Right;
#else
	sf::Event ev;
	while (window->pollEvent(ev))
	{
		if (ev.type == sf::Event::Closed)
		{
			window->close();
		}
	}

	const auto botaoEsquerdo = sf::Mouse::Left;
	const auto botaoDireito = sf::Mouse::Right;
#endif

	if (sf::Mouse::isButtonPressed(botaoEsquerdo) && cooldown >= 0.5f)
	{
		criarBola();
		cooldown = 0.f;
	}
	else if (sf::Mouse::isButtonPressed(botaoDireito) && !LBolas->empty() && cooldown >= 0.5f)
	{
		removerBola();
		cooldown = 0.f;
	}
}

void GerenciadorEventos::criarBola()
{
	Bola* bola = NULL;
	bola = new Bola("", 50.f, static_cast<sf::Vector2f> (sf::Mouse::getPosition(*window)), sf::Vector2f(200.f, 100.f), window, dt);
	LBolas->include(bola);
}

void GerenciadorEventos::removerBola()
{
	Bola* bola = LBolas->remove();
	delete bola;
}

void GerenciadorEventos::setListaBolas(ListaBolas* l)
{
	LBolas = l;
}
