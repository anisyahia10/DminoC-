#include "deck.hpp"
#include <cairomm/context.h>
#include "board.hpp"

Deck::Deck(Board* b)
    : Piece(b,0, 0, DOMINO_SIDE * 2, DOMINO_SIDE * 3)
     
{
    m_motion_flag = false;
}


void Deck::draw(const Cairo::RefPtr<Cairo::Context>& cr)
{
    cr->save();

    // boite extérieure
    cr->rectangle(xb(), yb(), width(), height());
    cr->set_source_rgb(0.2, 0.6, 0.2); // vert foncé
    cr->fill_preserve();
    cr->set_source_rgb(0, 0, 0);
    cr->stroke();

    // intérieur
    cr->rectangle(xb()+10, yb()+10, width()-20, height()-20);
    cr->set_source_rgb(0.7, 1.0, 0.7); // vert clair
    cr->fill();

    // le "?"
    cr->set_source_rgb(0.4, 0.4, 0.4);
    cr->set_font_size(40);

    Cairo::TextExtents ext;
    cr->get_text_extents("?", ext);

    double cx = xb() + width()/2;
    double cy = yb() + height()/2;

    cr->move_to(cx - ext.x_advance/2, cy + ext.height/2);
    if ((size_t) m_board->dominos_shown_num() == m_board->m_dominos.size())
    {
        cr->show_text("X");
    }else{
        cr->show_text("?");
    }
    
    

    cr->restore();
}


void Deck::on_button_press(double x, double y, int button, bool& raise_on_top)
{

    raise_on_top = false;

    double xb = this->xb();
    double yb = this->yb();
    double w  = this->width();
    double h  = this->height();


    double inner_x = xb + DECK_BORDER;
    double inner_y = yb + DECK_BORDER;
    double inner_w = w - 2*DECK_BORDER;
    double inner_h = h - 2*DECK_BORDER;


    if (x >= xb && x <= xb + w && y >= yb && y <= yb + h) {
        
        if (x >= inner_x && x <= inner_x + inner_w && y >= inner_y && y <= inner_y + inner_h) {
            motion_flag(false);
        } else {
          
           motion_flag(true);
        }
    } else {
        motion_flag(false);
    }


}

void Deck::on_button_release(double x, double y, int button)
{
    if (!motion_flag())
    {
        // centre du sabot
        double cx = xb() + width() / 2;
        double cy = yb() + height() / 2;

        m_board->reveal_next_domino(cx, cy);
    }

    motion_flag(false) ;

    Piece::on_button_release(x, y, button);
}


void Deck::on_motion_notify(double ev_x, double ev_y, double prev_x, double prev_y, int ev_button)
{
    if (!motion_flag()) return; 

    this->Piece::on_motion_notify(ev_x, ev_y, prev_x, prev_y, ev_button);
}
