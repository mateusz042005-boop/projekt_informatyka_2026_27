#ifndef ENDSCREEN_H
#define ENDSCREEN_H

class EndScreen {
private:
    static constexpr float DEFAULT_DURATION = 2.5f;

    float m_duration;
    float m_elapsed = 0.f;
    bool m_isVictory = false;
    bool m_finished = false;
    int m_score = 0;

public:
    explicit EndScreen(float durationSeconds = DEFAULT_DURATION);

    void show(bool victory, int score);
    void update(float dtSec);
    void skip();

    bool isFinished() const { return m_finished; }
    bool isVictory() const { return m_isVictory; }
    int getScore() const { return m_score; }
};

#endif