#include <iostream>
#include "MainWindow.hpp"

MainWindow::MainWindow (MyData& my)    {
        m_my = &my;

        // Fenêtre
        m_window.set_title ("Domino 1");
        m_window.set_size_request (my.win_width, my.win_height);
        m_window.add (m_vbox1);
        m_vbox1.pack_start (m_hbox1, false, false, 5);
m_button_new_game.signal_clicked()
    .connect(sigc::mem_fun(&(m_my->m_board), &Board::restart_game));



        // Boutons
        m_hbox1.pack_start (m_button_click_me, false, false, 5);
        CONNECT (m_button_click_me.signal_clicked, 
            MainWindow::button_click_me_on_clicked);
        m_hbox1.pack_end (m_button_quit, false, false, 5);
        CONNECT (m_button_quit.signal_clicked, 
            MainWindow::button_quit_on_clicked);
        m_hbox1.pack_start(m_button_shuffle, false, false, 5);
        CONNECT(m_button_shuffle.signal_clicked, MainWindow::button_shuffle_on_clicked);
        m_hbox1.pack_start(m_button_new_game, false, false, 5);
CONNECT(m_button_new_game.signal_clicked,
        MainWindow::button_new_game_on_clicked);




        // Zone de Dessin m_darea
        m_vbox1.pack_start (m_frame1, true, true, 2);
        m_frame1.set_border_width (2);
        m_frame1.add (m_darea);
        CONNECT (m_darea.signal_draw, MainWindow::darea_on_draw);

        m_darea.set_events (Gdk::BUTTON_PRESS_MASK |
                            Gdk::BUTTON_RELEASE_MASK |
                            Gdk::POINTER_MOTION_MASK |
                            Gdk::SCROLL_MASK );
                            

        CONNECT (m_darea.signal_button_press_event,
            MainWindow::darea_on_button_press);
        CONNECT (m_darea.signal_button_release_event,
            MainWindow::darea_on_button_release);
        CONNECT (m_darea.signal_motion_notify_event,
            MainWindow::darea_on_motion_notify);
        CONNECT (m_darea.signal_scroll_event,
            MainWindow::darea_on_scroll);
        CONNECT (m_darea.signal_size_allocate,
            MainWindow::darea_on_size_allocate);

        m_darea.set_can_focus (true);
        m_darea.grab_focus();
        CONNECT (m_darea.signal_key_press_event,
            MainWindow::darea_on_key_press);

        m_window.show_all();
    }

void MainWindow ::repaint_darea()
    {
        m_darea.queue_draw();   // force darea à se redessiner
    }

void MainWindow::button_quit_on_clicked()
    {
        Gtk::Main::quit();
    }

void MainWindow::button_click_me_on_clicked()
    {
        m_my->m_flag1 = !m_my->m_flag1;
        repaint_darea();
    }



void MainWindow::button_shuffle_on_clicked()
{
    m_my->m_board.shuffle_dominos();
    m_my->m_board.align_dominos_on_grid();
    repaint_darea();
}


bool MainWindow::darea_on_draw(const Cairo::RefPtr<Cairo::Context>& cr)
{
    cr->set_source_rgb(1, 1, 1);
    cr->paint(); 

    
  //  m_my->m_board.draw_dominos(cr);
    m_my->m_board.draw_magnetic_grid(cr, m_darea_width, m_darea_height);

    m_my->m_board.draw_pieces(cr);


    return true;
}

bool MainWindow::darea_on_scroll (GdkEventScroll *event)
    {
        std::cout << __func__ << " " << event->direction << " " <<
            event->x << " " << event->y << std::endl;

        return true;  // événement capté
    }

void MainWindow::darea_on_size_allocate (Gtk::Allocation& allocation)
    {
        m_darea_width = allocation.get_width();
        m_darea_height = allocation.get_height();
        std::cout << __func__ << " " << allocation.get_width() << " " << 
            allocation.get_height() << std::endl;
    }   
    
    
bool MainWindow:: darea_on_key_press (GdkEventKey *event)
    {
        switch (event->keyval) {
            case GDK_KEY_a :
                std::cout << "Touche a pressée" << std::endl;
                break;

            case GDK_KEY_KP_Add :
            case GDK_KEY_plus :
                std::cout << "Touche + pressée" << std::endl;
                break;

            default : std::cout << "Touche pressée : GDK_KEY_" << 
                gdk_keyval_name(event->keyval) << std::endl;
        }
        return true;  // événement capté
    }





void MainWindow::button_new_game_on_clicked()
{
    m_my->m_board.restart_game();
    repaint_darea();
}



bool MainWindow::darea_on_button_press(GdkEventButton* event)
{

    bool raise = false;

   
if (m_my->m_board.find_piece_clicked(event->x, event->y))
    {
        int p = m_my->m_board.piece_num_clicked();
        Piece* piece = m_my->m_board.m_pieces[p];

        piece->on_button_press(event->x, event->y, event->button, raise);

        
            m_my->m_board.move_piece_to_top(p);
            m_my->m_prev_x = event->x;
            m_my->m_prev_y = event->y;
        

        repaint_darea();
        return true;     
}

    return false;
}




    bool MainWindow::darea_on_motion_notify(GdkEventMotion* event)
{



    int p = m_my->m_board.piece_num_clicked();
    if (p != -1)
    {
        Piece* piece = m_my->m_board.m_pieces[p];

        piece->on_motion_notify(event->x, event->y,
                               m_my->m_prev_x, m_my->m_prev_y,
                               event->state);

        m_my->m_prev_x = event->x;
        m_my->m_prev_y = event->y;

        repaint_darea();
        return true;   
    }




    return true;
}



bool MainWindow::darea_on_button_release(GdkEventButton* event)
{

    // ---  Gérer les pièces ---
    int p = m_my->m_board.piece_num_clicked();
    if (p != -1)
    {
        Piece* piece = m_my->m_board.m_pieces[p];
        piece->place_on_magnetic_grid(DOMINO_SIDE/2.0, DOMINO_SIDE);

        piece->on_button_release(event->x, event->y, event->button);

        repaint_darea();
    }
    m_my->m_board.piece_num_clicked(-1);  



 

    return true;
}











