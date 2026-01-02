#pragma once
#include "utils.hpp"



class Board;
class Piece{

public:
    virtual void draw (const CairoContext& cr);
    virtual bool is_clicked (double ev_x, double ev_y);
    virtual void on_button_press (double ev_x, double ev_y, int ev_button, bool& raise_on_top);
    virtual void on_button_release (double ev_x, double ev_y, int ev_button);
    virtual void on_motion_notify (double ev_x, double ev_y, double prev_x, double prev_y, int ev_button);
    Piece(Board* board, double x = 0, double y = 0, double width = 40, double height = 20);
    void get_closer_magnet(double grid_side, int& x_mag, int& y_mag);
    bool place_on_magnetic_grid(double grid_side, double dist_threshold);
    double xb() const{
        return m_xb;
    }
    double yb() const{
        return m_yb;
    }
    
    void xb(double v){
        m_xb = v;
    }

    void yb(double v){
        m_yb = v;
    }

    double width() const{
        return m_width;
    }
    double height() const{
        return m_height;
    }

    void width(double v){
        m_width = v;
    }

    void height(double v){
        m_height = v;
    }

    


protected:
    Board* m_board;
    double m_xb ;
    double m_yb;
    double m_width ;
    double m_height ;
    


};