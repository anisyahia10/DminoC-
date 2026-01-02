#include <iostream>
#include "piece.hpp"
#include "board.hpp"



Piece::Piece(Board* board, double x , double y , double width , double height)
    : m_board(board), m_xb(x), m_yb(y), m_width(width), m_height(height) {}

void Piece::draw(const CairoContext& cr)
{
    cr->save();

    cr->rectangle(m_xb, m_yb, m_width, m_height);
    cr->set_source_rgb(0.7, 1.0, 0.7);  
    cr->fill_preserve();
    cr->set_source_rgb(0, 0, 0);
    cr->stroke();

    cr->restore();
}

bool Piece::is_clicked(double ev_x, double ev_y)
{
    return (
        ev_x >= xb() && ev_x <= xb() + width() &&
        ev_y >= yb() && ev_y <= yb() + height()
    );
}

void Piece::on_button_press(double ev_x, double ev_y, int ev_button, bool& raise_on_top)
{
    std::cout << __func__ << " " << ev_x << " " << ev_y
              << " btn=" << ev_button << " raise=" << raise_on_top << std::endl;

    raise_on_top = true;  
}

void Piece::on_button_release(double ev_x, double ev_y, int ev_button)
{
    std::cout << __func__ << " " << ev_x << " " << ev_y
              << " btn=" << ev_button << std::endl;
}

void Piece::on_motion_notify(double ev_x, double ev_y,
                             double prev_x, double prev_y,
                             int ev_button)
{
    double dx = ev_x - prev_x;
    double dy = ev_y - prev_y;

    m_xb += dx;
    m_yb += dy;

   
    std::cout << __func__ << " moved by dx=" << dx << " dy=" << dy
              << " new xb=" << m_xb << " yb=" << m_yb
              << " btn=" << ev_button << std::endl;

}

void Piece::get_closer_magnet(double grid_side, int& x_mag, int& y_mag)
{
    x_mag = get_magnet_coord(grid_side, m_xb);
    y_mag = get_magnet_coord(grid_side, m_yb);
}


bool Piece::place_on_magnetic_grid(double grid_side, double dist_threshold)
{
    int x_mag, y_mag;
    get_closer_magnet(grid_side, x_mag, y_mag);

   
    double x_target = x_mag * grid_side;
    double y_target = y_mag * grid_side;

    double dx = m_xb - x_target;
    double dy = m_yb - y_target;
    double distance = sqrt(dx*dx + dy*dy);

    if(distance <= dist_threshold)
    {
        m_xb = x_target;
        m_yb = y_target;
        return true;
    }
    return false;
}


