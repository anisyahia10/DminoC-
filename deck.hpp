#pragma once

#include "piece.hpp"
#include "domino.hpp"


class Deck : public Piece {
public:
    static constexpr double DECK_BORDER = 10.0;
    Deck(Board* b);


    void draw(const Cairo::RefPtr<Cairo::Context>& cr) override;
    void on_button_press(double x, double y, int button, bool& raise_on_top) override;

    void on_button_release(double ev_x, double ev_y, int ev_button) override;
    void on_motion_notify(double ev_x, double ev_y, double prev_x, double prev_y, int ev_button) override;
    void motion_flag(bool v){
        m_motion_flag = v;
    }
    bool motion_flag(){
        return m_motion_flag;
    }

private:

    bool m_motion_flag = false;    
};
