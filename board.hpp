#pragma once
#include <vector>
#include "domino.hpp"
#include "deck.hpp"
#include "utils.tpp"



class Board {
public:
    std::vector<Piece*> m_pieces;
    std::vector<Domino> m_dominos;
    Deck m_deck;


    

    Board();
    void populate_dominos();
    void populate_pieces();


    void draw_pieces(const CairoContext& cr);
    void restart_game();

    void move_piece_to_top(int i);

    void shuffle_dominos();


    void reveal_next_domino(double x, double y);
    bool find_piece_clicked(double x, double y);
    void draw_magnetic_grid(const Cairo::RefPtr<Cairo::Context>& cr,int width, int height);
    bool validate_domino_position (Domino& domino);
    void find_bounding_box(BoundingBox &bbox);
    void fill_marking_pieces(Grid2D<int>& grid, const BoundingBox& bbox, int gxmin, int gymin);


  
    int piece_num_clicked() const {
        return m_piece_num_clicked;
    }


    void piece_num_clicked(int v) { m_piece_num_clicked = v; }

    void align_dominos_on_grid();

    int dominos_shown_num(){
        return m_dominos_shown_num;
    }



private:
   
    int m_piece_num_clicked = -1;  
    int m_dominos_shown_num = 0;
    bool marking_is_empty(const Grid2D<int>& grid, const BoundingBox& bbox, Domino& d, int gxmin, int gymin);
    bool check_neighbours(const Grid2D<int>& grid, const BoundingBox& bbox, Domino& d, int gxmin, int gymin);

};
