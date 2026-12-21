#include "EndScreen.h"

EndScreen::EndScreen(float durationSeconds)
    : m_duration(durationSeconds)
{
}

void EndScreen::show(bool victory, int score)
{
    m_isVictory = victory;
    m_score = score;
    m_elapsed = 0.f;
    m_finished = false;
}

void EndScreen::update(float dtSec)
{
    if (m_finished) return;

    if (dtSec > 0.f)
    {
        m_elapsed += dtSec;
    }

    if (m_elapsed >= m_duration)
    {
        m_finished = true;
    }
}

void EndScreen::skip()
{
    m_finished = true;
}