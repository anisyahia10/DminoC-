#pragma once
#include "utils.hpp"
#include "piece.hpp" 

class Domino: public Piece {
public:


    //static constexpr double DOMINO_SIDE = 60.0;
    static constexpr double RIVET_RADIUS = 5.0;

    Domino(Board* board,int a = 6, int b = 2);

    int a() const { return m_a; }
    void a(int v) { m_a = v; }

    int b() const { return m_b; }
    void b(int v) { m_b = v; }

    double xc() const  { return m_xb + m_width/2; }
    void xc(double v)  { m_xb = v - m_width/2; }
    double yc() const  { return m_yb + m_height/2; }
    void yc(double v)  { m_yb = v - m_height/2; }

    int angle() const { return m_angle; }
    void angle(int v) { m_angle = v; }


    bool validated() const { return m_validated; }
    void validated(bool v) { m_validated = v; }

    void draw(const CairoContext& cr) override ;
    void on_button_release(double ev_x, double ev_y, int ev_button) override;
    bool is_clicked(double ev_x, double ev_y) override;
    


    

private:
    int m_a;
    int m_b;
    bool m_validated;
    int m_angle;
    void draw_points(const CairoContext& cr, double cx, double cy, int n) ; // rotation : 0, 90, 180, 270
    bool rivet_is_clicked(double ev_x, double ev_y);

    
};
