#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Control.h"
#include "EndScreen.h"
#include "Game.h"
#include "GameState.h"
#include "Input.h"
#include "Menu.h"
#include "Paletka.h"
#include "Pilka.h"
#include "ScoreBoard.h"
#include "Stone.h"
#include "Types.h"

class TestRunner {
private:
    int m_zdane = 0;
    int m_niezdane = 0;

public:
    void sprawdzWarunek(bool warunek, const std::string& opis) {
        if (warunek) {
            m_zdane++;
        } else {
            m_niezdane++;
            std::cerr << "  [BLAD] " << opis << "\n";
        }
    }

    template <typename T>
    void sprawdzRowne(const T& aktualne, const T& oczekiwane, const std::string& opis) {
        if (aktualne == oczekiwane) {
            m_zdane++;
        } else {
            m_niezdane++;
            std::cerr << "  [BLAD] " << opis
                      << " (otrzymano: " << aktualne
                      << ", oczekiwano: " << oczekiwane << ")\n";
        }
    }

    void sprawdzBlisko(float aktualne, float oczekiwane, float eps, const std::string& opis) {
        if (std::fabs(aktualne - oczekiwane) <= eps) {
            m_zdane++;
        } else {
            m_niezdane++;
            std::cerr << "  [BLAD] " << opis
                      << " (otrzymano: " << aktualne
                      << ", oczekiwano: " << oczekiwane << ")\n";
        }
    }

    int podsumowanie() const {
        std::cout << "\n=== PODSUMOWANIE TESTOW ===\n"
                  << "Zdane:    " << m_zdane << "\n"
                  << "Niezdane: " << m_niezdane << "\n";
        return (m_niezdane == 0) ? 0 : 1;
    }
};

void testPaletka(TestRunner& tr) {
    std::cout << "[Testy: Paletka]\n";
    Paletka p(400.f, 550.f, 100.f, 20.f, 480.f);

    tr.sprawdzBlisko(p.getX(), 400.f, 0.01f, "Pozycja poczatkowa X");
    tr.sprawdzBlisko(p.getY(), 550.f, 0.01f, "Pozycja poczatkowa Y");

    p.moveLeft(0.5f);
    tr.sprawdzBlisko(p.getX(), 160.f, 0.01f, "Ruch w lewo z dt");

    p.moveRight(0.25f);
    tr.sprawdzBlisko(p.getX(), 280.f, 0.01f, "Ruch w prawo z dt");

    p.setPosition({-50.f, 550.f});
    p.clampToBounds(800.f);
    tr.sprawdzBlisko(p.getX(), 50.f, 0.01f, "Ograniczenie przy lewej krawedzi");

    p.setPosition({900.f, 550.f});
    p.clampToBounds(800.f);
    tr.sprawdzBlisko(p.getX(), 750.f, 0.01f, "Ograniczenie przy prawej krawedzi");
}

void testPilka(TestRunner& tr) {
    std::cout << "[Testy: Pilka]\n";
    Pilka b(400.f, 300.f, 200.f, -100.f, 8.f);

    b.move(0.5f);
    tr.sprawdzBlisko(b.getX(), 500.f, 0.01f, "Przesuniecie X z dt");
    tr.sprawdzBlisko(b.getY(), 250.f, 0.01f, "Przesuniecie Y z dt");

    b.bounceX();
    b.bounceY();
    tr.sprawdzBlisko(b.getVx(), -200.f, 0.01f, "Odbicie bounceX");
    tr.sprawdzBlisko(b.getVy(), 100.f, 0.01f, "Odbicie bounceY");

    b.reset({2.f, 300.f}, {-200.f, 100.f});
    b.collideWalls(800.f, 600.f);
    tr.sprawdzBlisko(b.getX(), 8.f, 0.01f, "Korekta pozycji przy lewej scianie");
    tr.sprawdzWarunek(b.getVx() > 0.f, "Odbicie od lewej sciany (vx > 0)");

    b.reset({798.f, 300.f}, {200.f, 100.f});
    b.collideWalls(800.f, 600.f);
    tr.sprawdzBlisko(b.getX(), 792.f, 0.01f, "Korekta pozycji przy prawej scianie");
    tr.sprawdzWarunek(b.getVx() < 0.f, "Odbicie od prawej sciany (vx < 0)");

    b.reset({400.f, 3.f}, {200.f, -100.f});
    b.collideWalls(800.f, 600.f);
    tr.sprawdzBlisko(b.getY(), 8.f, 0.01f, "Korekta pozycji przy suficie");
    tr.sprawdzWarunek(b.getVy() > 0.f, "Odbicie od sufitu (vy > 0)");

    Paletka p(400.f, 550.f, 100.f, 20.f, 480.f);
    b.reset({400.f, 535.f}, {100.f, 200.f});
    tr.sprawdzWarunek(b.collidePaddle(p), "Wykrycie trafienia w paletke");
    tr.sprawdzWarunek(b.getVy() < 0.f, "Odbicie pilki w gore od paletki");
    tr.sprawdzBlisko(b.getY(), 532.f, 0.01f, "Ustawienie pilki nad paletka");

    b.reset({200.f, 535.f}, {100.f, 200.f});
    tr.sprawdzWarunek(!b.collidePaddle(p), "Brak falszywej kolizji obok paletki");
    tr.sprawdzBlisko(b.getVy(), 200.f, 0.01f, "Brak zmiany predkosci przy pudle");
}

void testStone(TestRunner& tr) {
    std::cout << "[Testy: Stone]\n";
    Stone s({100.f, 50.f}, {80.f, 25.f}, 2);

    tr.sprawdzRowne(s.getHP(), 2, "Poczatkowe HP bloku");
    tr.sprawdzWarunek(!s.isDestroyed(), "Blok niezniszczony na starcie");

    s.trafienie();
    tr.sprawdzRowne(s.getHP(), 1, "HP po 1. trafieniu");
    tr.sprawdzWarunek(!s.isDestroyed(), "Blok zyje po 1. trafieniu");

    s.trafienie();
    tr.sprawdzRowne(s.getHP(), 0, "HP po 2. trafieniu");
    tr.sprawdzWarunek(s.isDestroyed(), "Blok zniszczony przy HP == 0");

    s.trafienie();
    tr.sprawdzRowne(s.getHP(), 0, "HP nie spada ponizej 0 po kolejnych trafieniach");

    Stone martwy({0.f, 0.f}, {50.f, 20.f}, 0);
    tr.sprawdzWarunek(martwy.isDestroyed(), "Blok utworzony z L=0 jest od razu zniszczony");
}

void testGameState(TestRunner& tr) {
    std::cout << "[Testy: GameState]\n";
    const std::string plikTestowy = "test_zapis.txt";
    const std::string plikUszkodzony = "test_uszkodzony.txt";

    Paletka p(320.5f, 550.f, 100.f, 20.f, 480.f);
    Pilka b(410.25f, 290.75f, -240.f, -180.f, 8.f);

    std::vector<Stone> bloki;
    bloki.emplace_back(Vec2{10.f, 50.f}, Vec2{100.f, 25.f}, 3);
    bloki.emplace_back(Vec2{120.f, 50.f}, Vec2{100.f, 25.f}, 1);
    bloki.back().trafienie();

    GameState zapis(p, b, bloki, 25);
    tr.sprawdzRowne(zapis.getBlocks().size(), static_cast<std::size_t>(1),
                    "capture() pomija zniszczone bloki");
    tr.sprawdzWarunek(zapis.saveToFile(plikTestowy), "Zapis stanu do pliku");

    GameState odczyt;
    tr.sprawdzWarunek(odczyt.loadFromFile(plikTestowy), "Odczyt stanu z pliku");
    tr.sprawdzBlisko(odczyt.getPaddlePosition().x, 320.5f, 0.01f, "Odczytana pozycja paletki X");
    tr.sprawdzBlisko(odczyt.getBallPosition().x, 410.25f, 0.01f, "Odczytana pozycja pilki X");
    tr.sprawdzBlisko(odczyt.getBallVelocity().x, -240.f, 0.01f, "Odczytana predkosc pilki Vx");
    tr.sprawdzRowne(odczyt.getScore(), 25, "Odczytany wynik z pliku");
    tr.sprawdzRowne(odczyt.getBlocks().size(), static_cast<std::size_t>(1), "Odczytana liczba blokow");

    Paletka p2(0.f, 0.f, 100.f, 20.f, 480.f);
    Pilka b2(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> bloki2;
    odczyt.apply(p2, b2, bloki2, {100.f, 25.f});
    tr.sprawdzBlisko(p2.getX(), 320.5f, 0.01f, "apply() ustawia paletke");
    tr.sprawdzBlisko(b2.getVy(), -180.f, 0.01f, "apply() ustawia predkosc pilki");
    tr.sprawdzRowne(bloki2.size(), static_cast<std::size_t>(1), "apply() odtwarza bloki");

    {
        std::ofstream bad(plikUszkodzony);
        bad << "PADDLE 100 200\nUSZKODZONY_FORMAT\n";
    }
    tr.sprawdzWarunek(!odczyt.loadFromFile(plikUszkodzony), "Odrzucenie uszkodzonego pliku");
    tr.sprawdzBlisko(odczyt.getPaddlePosition().x, 320.5f, 0.01f,
                     "Zachowanie poprzedniego stanu po nieudanym odczycie");
    tr.sprawdzWarunek(!odczyt.loadFromFile("plik_ktory_nie_istnieje_123.txt"),
                      "Odrzucenie nieistniejacego pliku");

    std::remove(plikTestowy.c_str());
    std::remove(plikUszkodzony.c_str());
}

void testGame(TestRunner& tr) {
    std::cout << "[Testy: Game]\n";
    Game g;

    tr.sprawdzRowne(g.getBloki().size(), static_cast<std::size_t>(42), "Poczatkowa liczba blokow (6x7)");
    tr.sprawdzWarunek(!g.isGameOver(), "Gra nie jest przegrana na starcie");
    tr.sprawdzWarunek(!g.isVictory(), "Gra nie jest wygrana na starcie");

    g.update(0.05f, -1);
    tr.sprawdzBlisko(g.getPaletka().getX(), 376.f, 0.01f, "Game::update() przesuwa paletke w lewo");

    g.update(0.05f, 1);
    tr.sprawdzBlisko(g.getPaletka().getX(), 400.f, 0.01f, "Game::update() przesuwa paletke w prawo");

    Paletka p(400.f, 550.f, 100.f, 20.f, 480.f);
    Pilka bHit(150.f, 132.f, 0.f, -200.f, 8.f);
    std::vector<Stone> jedenBlok;
    jedenBlok.emplace_back(Vec2{100.f, 100.f}, Vec2{131.67f, 25.f}, 1);

    g.applySnapshot(GameState(p, bHit, jedenBlok));
    g.update(0.05f, 0);
    tr.sprawdzRowne(g.getBloki().size(), static_cast<std::size_t>(0), "Zniszczony blok znika z wektora");
    tr.sprawdzWarunek(g.getPilka().getVy() > 0.f, "Pilka odbija sie po trafieniu bloku");
    tr.sprawdzWarunek(g.isVictory(), "Wykrycie wygranej po zbiciu wszystkich blokow");

    Pilka bMiss(400.f, 605.f, 0.f, 200.f, 8.f);
    g.applySnapshot(GameState(p, bMiss, jedenBlok));
    g.update(0.05f, 0);
    tr.sprawdzWarunek(g.isGameOver(), "Wykrycie przegranej po wypadnieciu pilki");

    std::vector<Stone> niebieskiBlok;
    niebieskiBlok.emplace_back(Vec2{100.f, 100.f}, Vec2{131.67f, 25.f}, 3);

    g.applySnapshot(GameState(p, bHit, niebieskiBlok, 0));
    g.update(0.05f, 0);
    tr.sprawdzRowne(g.getWynik(), 3, "Trafienie niebieskiego bloku daje +3 pkt");

    g.applySnapshot(GameState(p, bHit, g.getBloki(), g.getWynik()));
    g.update(0.05f, 0);
    tr.sprawdzRowne(g.getWynik(), 5, "Trafienie zoltego bloku daje +2 pkt (razem 5)");

    g.applySnapshot(GameState(p, bHit, g.getBloki(), g.getWynik()));
    g.update(0.05f, 0);
    tr.sprawdzRowne(g.getWynik(), 6, "Trafienie czerwonego bloku daje +1 pkt (razem 6)");

    g.reset();
    tr.sprawdzWarunek(!g.isGameOver() && !g.isVictory(), "reset() zeruje flagi konca gry");
    tr.sprawdzRowne(g.getBloki().size(), static_cast<std::size_t>(42), "reset() odbudowuje 42 bloki");
    tr.sprawdzRowne(g.getOdbicia(), 0, "reset() zeruje licznik odbic");
    tr.sprawdzBlisko(std::fabs(g.getPilka().getVx()), 240.f, 0.01f,
                     "reset() ustawia startowe Vx na +240 lub -240");

    // Pauza zamraza ruch paletki i pilki
    tr.sprawdzWarunek(!g.isPaused(), "Gra nie jest zapauzowana po resecie");
    const float startPalX = g.getPaletka().getX();
    const float startPilX = g.getPilka().getX();
    const float startPilY = g.getPilka().getY();

    g.togglePause();
    tr.sprawdzWarunek(g.isPaused(), "togglePause() wlacza pauze");

    g.update(0.05f, 1);
    tr.sprawdzBlisko(g.getPaletka().getX(), startPalX, 0.01f, "Paletka nie rusza sie podczas pauzy");
    tr.sprawdzBlisko(g.getPilka().getX(), startPilX, 0.01f, "Pilka nie rusza sie w osi X podczas pauzy");
    tr.sprawdzBlisko(g.getPilka().getY(), startPilY, 0.01f, "Pilka nie rusza sie w osi Y podczas pauzy");

    g.togglePause();
    tr.sprawdzWarunek(!g.isPaused(), "Ponowne togglePause() wznawia gre");

    g.update(0.05f, 1);
    tr.sprawdzBlisko(g.getPaletka().getX(), 424.f, 0.01f, "Po wznowieniu paletka ponownie reaguje na ruch");

    g.setPaused(true);
    g.reset();
    tr.sprawdzWarunek(!g.isPaused(), "reset() wylacza aktywna pauze");
}

void testMenu(TestRunner& tr) {
    std::cout << "[Testy: Menu]\n";
    Menu m;

    tr.sprawdzRowne(m.getSelectedItem(), 0, "Domyslnie zaznaczona opcja 0");
    m.przesunD();
    tr.sprawdzRowne(m.getSelectedItem(), 1, "przesunD() przechodzi z 0 na 1");
    m.przesunG();
    tr.sprawdzRowne(m.getSelectedItem(), 0, "przesunG() wraca z 1 na 0");
    m.przesunG();
    tr.sprawdzRowne(m.getSelectedItem(), 3, "przesunG() zawija z 0 na ostatnia opcje (3)");
    m.przesunD();
    tr.sprawdzRowne(m.getSelectedItem(), 0, "przesunD() zawija z 3 z powrotem na 0");
}

void testScoreBoard(TestRunner& tr) {
    std::cout << "[Testy: ScoreBoard]\n";
    const std::string plik = "test_wyniki.txt";
    ScoreBoard sb;

    sb.addScore(10, "2026-12-10", "12:30");
    sb.addScore(50, "2026-12-11", "18:45");
    sb.addScore(30);
    sb.addScore(-5, "2026-12-12", "09:00");

    tr.sprawdzRowne(sb.getScores().size(), static_cast<std::size_t>(3), "Liczba zapisanych wynikow");
    tr.sprawdzRowne(sb.getScores()[0].points, 50, "Najwyzszy wynik na 1. miejscu");
    tr.sprawdzRowne(sb.getScores()[0].date, std::string("2026-12-11"), "Data przypisana do wyniku");
    tr.sprawdzRowne(sb.getScores()[0].time, std::string("18:45"), "Godzina przypisana do wyniku");
    tr.sprawdzRowne(sb.getScores()[1].points, 30, "Drugi wynik po sortowaniu");
    tr.sprawdzRowne(sb.getScores()[1].date.size(), static_cast<std::size_t>(10),
                    "Automatyczna data ma format RRRR-MM-DD (10 znakow)");
    tr.sprawdzRowne(sb.getScores()[1].time.size(), static_cast<std::size_t>(5),
                    "Automatyczna godzina ma format GG:MM (5 znakow)");
    tr.sprawdzRowne(sb.getScores()[2].points, 10, "Najnizszy wynik na koncu");

    tr.sprawdzWarunek(sb.saveToFile(plik), "Zapis wynikow z datami i godzinami do pliku");

    ScoreBoard sb2;
    tr.sprawdzWarunek(sb2.loadFromFile(plik), "Odczyt wynikow z datami i godzinami z pliku");
    tr.sprawdzRowne(sb2.getScores().size(), static_cast<std::size_t>(3), "Liczba odczytanych wynikow");
    tr.sprawdzRowne(sb2.getScores()[0].points, 50, "Odczytany najlepszy wynik == 50");
    tr.sprawdzRowne(sb2.getScores()[0].date, std::string("2026-12-11"), "Odczytana data najlepszego wyniku");
    tr.sprawdzRowne(sb2.getScores()[0].time, std::string("18:45"), "Odczytana godzina najlepszego wyniku");

    for (int i = 1; i <= 15; ++i) {
        sb2.addScore(i * 10, "2026-12-13", "20:00");
    }
    tr.sprawdzRowne(sb2.getScores().size(), static_cast<std::size_t>(10), "Limit maksymalnie 10 wynikow");
    tr.sprawdzRowne(sb2.getScores()[0].points, 150, "Najwyzszy wynik po przekroczeniu limitu == 150");

    sb2.clear();
    tr.sprawdzRowne(sb2.getScores().size(), static_cast<std::size_t>(0), "clear() czysci tabele w pamieci");
    tr.sprawdzWarunek(sb2.saveToFile(plik), "Zapis pustej tabeli po resecie");

    ScoreBoard sb3;
    sb3.addScore(99, "2026-01-01", "10:00");
    tr.sprawdzWarunek(sb3.loadFromFile(plik), "Odczyt pustego pliku po resecie");
    tr.sprawdzRowne(sb3.getScores().size(), static_cast<std::size_t>(0), "Po wczytaniu pustego pliku tabela jest pusta");

    std::remove(plik.c_str());
}

void testEndScreen(TestRunner& tr) {
    std::cout << "[Testy: EndScreen]\n";
    EndScreen es(2.0f);

    es.show(true, 42);
    tr.sprawdzWarunek(es.isVictory(), "show(true) ustawia stan wygranej");
    tr.sprawdzRowne(es.getScore(), 42, "show() zapamietuje wynik");
    tr.sprawdzWarunek(!es.isFinished(), "Ekran aktywny zaraz po show()");

    es.update(1.0f);
    tr.sprawdzWarunek(!es.isFinished(), "Ekran nadal aktywny po 1.0s (< 2.0s)");

    es.update(1.1f);
    tr.sprawdzWarunek(es.isFinished(), "Ekran konczy sie automatycznie po uplywie czasu");

    es.show(false, 10);
    tr.sprawdzWarunek(!es.isVictory(), "show(false) ustawia stan przegranej");
    tr.sprawdzWarunek(!es.isFinished(), "show() resetuje flage zakonczenia");

    es.skip();
    tr.sprawdzWarunek(es.isFinished(), "skip() natychmiast konczy wyswietlanie ekranu");
}

void testControl(TestRunner& tr) {
    std::cout << "[Testy: Control]\n";
    Control c;

    tr.sprawdzWarunek(c.getState() == AppState::Menu, "Stan poczatkowy to Menu");

    c.handleAction(InputAction::MenuDown);
    tr.sprawdzRowne(c.getMenu().getSelectedItem(), 1, "MenuDown przesuwa menu w dol");

    c.handleAction(InputAction::MenuUp);
    tr.sprawdzRowne(c.getMenu().getSelectedItem(), 0, "MenuUp przesuwa menu w gore");

    c.handleAction(InputAction::Confirm);
    tr.sprawdzWarunek(c.getState() == AppState::Playing, "Confirm na opcji 0 wlacza gre");

    c.handleAction(InputAction::Pause);
    tr.sprawdzWarunek(c.getGame().isPaused(), "Pause w trakcie gry wlacza pauze");

    c.handleAction(InputAction::Pause);
    tr.sprawdzWarunek(!c.getGame().isPaused(), "Ponowne Pause wznawia gre");

    c.handleAction(InputAction::Back);
    tr.sprawdzWarunek(c.getState() == AppState::Menu, "Back w grze wraca do Menu");

    c.handleAction(InputAction::Back);
    tr.sprawdzWarunek(c.getState() == AppState::Exiting, "Back w Menu ustawia Exiting");
}

void testInput(TestRunner& tr) {
    std::cout << "[Testy: Input]\n";
    Input in;

    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::W) == InputAction::MenuUp, "W -> MenuUp");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::S) == InputAction::MenuDown, "S -> MenuDown");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::Enter) == InputAction::Confirm, "Enter -> Confirm");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::Escape) == InputAction::Back, "Escape -> Back");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::Space) == InputAction::Pause, "Space -> Pause");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::F5) == InputAction::SaveGame, "F5 -> SaveGame");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::R) == InputAction::ResetScores, "R -> ResetScores");
    tr.sprawdzWarunek(in.mapScancode(sf::Keyboard::Scancode::Z) == InputAction::None, "Nieprzypisany klawisz -> None");

    tr.sprawdzRowne(in.computePaddleDirection(false, false), 0, "Brak klawiszy -> 0");
    tr.sprawdzRowne(in.computePaddleDirection(true, false), -1, "Tylko lewo -> -1");
    tr.sprawdzRowne(in.computePaddleDirection(false, true), 1, "Tylko prawo -> +1");
    tr.sprawdzRowne(in.computePaddleDirection(true, true), 0, "Lewo i prawo naraz -> 0");
}

int main(int argc, char* argv[]) {
    TestRunner tr;

    if (argc == 1) {
        testPaletka(tr);
        testPilka(tr);
        testStone(tr);
        testGameState(tr);
        testGame(tr);
        testMenu(tr);
        testScoreBoard(tr);
        testEndScreen(tr);
        testControl(tr);
        testInput(tr);
    } else {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "paletka")           testPaletka(tr);
            else if (arg == "pilka")        testPilka(tr);
            else if (arg == "stone")        testStone(tr);
            else if (arg == "gamestate")    testGameState(tr);
            else if (arg == "game")         testGame(tr);
            else if (arg == "menu")         testMenu(tr);
            else if (arg == "scoreboard")   testScoreBoard(tr);
            else if (arg == "endscreen")    testEndScreen(tr);
            else if (arg == "control")      testControl(tr);
            else if (arg == "input")        testInput(tr);
            else {
                std::cerr << "Nieznany zestaw testow: " << arg
                          << " (dostepne: paletka, pilka, stone, gamestate, game, menu, scoreboard, endscreen, control, input)\n";
                return 1;
            }
        }
    }

    return tr.podsumowanie();
}