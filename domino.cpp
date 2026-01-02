#include <cmath>
#include "domino.hpp"
#include "board.hpp"


Domino::Domino(Board* board, int a, int b)
    : Piece(board, 0, 0, DOMINO_SIDE*2, DOMINO_SIDE), m_a(a), m_b(b)
{
    m_angle = 90;
    m_validated = false;
}



void Domino::draw(const CairoContext& cr)  {
    cr->save();

    cr->translate(xc(), yc());
    cr->rotate(m_angle * M_PI / 180.0);

    double w = 2 * DOMINO_SIDE;
    double h = DOMINO_SIDE;

    if(validated()){
        cr->set_source_rgb(0.7, 0.7, 1.0);
    }else{
        cr->set_source_rgb(1.0, 1.0, 0.6);
    }

    
    cr->rectangle(-w / 2, -h / 2, w, h);
    cr->fill_preserve();

    cr->set_source_rgb(0, 0, 0);
    cr->set_line_width(2);
    cr->stroke();

    cr->move_to(0, -h / 2);
    cr->line_to(0, h / 2);
    cr->stroke();

    cr->set_source_rgb(0.3, 0.3, 0.3);
    cr->arc(0, 0, RIVET_RADIUS, 0, 2 * M_PI);
    cr->fill();

    draw_points(cr, -DOMINO_SIDE / 2, 0, m_a);
    draw_points(cr, DOMINO_SIDE / 2, 0, m_b);

    cr->restore();
}

void Domino::draw_points(const CairoContext& cr, double cx, double cy, int n)  {
    double r = 5;
    cr->set_source_rgb(0, 0, 0);

    switch (n) {
        case 0: break;
        case 1: cr->arc(cx, cy, r, 0, 2 * M_PI); cr->fill(); break;
        case 2:
            cr->arc(cx - 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            break;
        case 3:
            cr->arc(cx - 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx, cy, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            break;
        case 4:
            cr->arc(cx - 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx - 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            break;
        case 5:
            cr->arc(cx - 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx - 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx, cy, r, 0, 2 * M_PI); cr->fill();
            break;
        case 6:
            cr->arc(cx - 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx - 11, cy, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx - 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy - 11, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy, r, 0, 2 * M_PI); cr->fill();
            cr->arc(cx + 11, cy + 11, r, 0, 2 * M_PI); cr->fill();
            break;
    }
}

bool Domino::rivet_is_clicked(double ev_x, double ev_y) {
    double dx = ev_x - xc();
    double dy = ev_y - yc();
    double dist = sqrt(dx * dx + dy * dy);
    return dist <= RIVET_RADIUS;
}


void Domino::on_button_release(double ev_x, double ev_y, int ev_button)
{
    bool snapped = place_on_magnetic_grid(DOMINO_SIDE/2.0, DOMINO_SIDE);

    if (snapped)
    {
        bool ok = m_board->validate_domino_position(*this);
        validated(ok);
    }
    else
    {
        validated(false);
    }
    
    if (rivet_is_clicked(ev_x, ev_y))
    {
        m_angle = (m_angle + 90) % 360;

    }
    Piece::on_button_release(ev_x, ev_y, ev_button);
}

bool Domino::is_clicked(double ev_x, double ev_y)
{
    
    double dx = ev_x - xc();
    double dy = ev_y - yc();

    
    double angle_rad = -m_angle * M_PI / 180.0;
    double xr = dx * cos(angle_rad) - dy * sin(angle_rad);
    double yr = dx * sin(angle_rad) + dy * cos(angle_rad);

    double w = 2 * DOMINO_SIDE;
    double h = DOMINO_SIDE;

    return (xr >= -w/2 && xr <= w/2 && yr >= -h/2 && yr <= h/2);
}




