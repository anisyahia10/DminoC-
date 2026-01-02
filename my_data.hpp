#pragma once
#include "board.hpp"

class MyData {
public:
    int win_width = 1025;
    int win_height = 825;
    int m_mouse_button_num_pressed = 0;
    int m_flag1 = 1;

    

    Board m_board;
    
    double m_prev_x, m_prev_y;

    MyData();
};
