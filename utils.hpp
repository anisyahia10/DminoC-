#pragma once
#include <gtkmm-3.0/gtkmm.h>
#include <iostream>  
#include <iomanip>

// Pour connecter un signal à une fonction
#define CONNECT(signal, func) \
    signal().connect(sigc::mem_fun(*this, &func))

// Pour les dessins avec Cairo
typedef ::Cairo::RefPtr<::Cairo::Context> CairoContext;


extern const double PI;

static constexpr double DOMINO_SIDE = 60.0;
int get_magnet_coord(double grid_side, double t);

struct BoundingBox {
    double m_xmin = 0, m_xmax = 0, m_ymin = 0, m_ymax = 0;

    void init(double xmin, double xmax, double ymin, double ymax) {
        m_xmin = xmin; m_xmax = xmax;
        m_ymin = ymin; m_ymax = ymax;
    }

    void update_min(double x, double y) {
        m_xmin = std::min(m_xmin, x);
        m_ymin = std::min(m_ymin, y);
    }

    void update_max(double x, double y) {
        m_xmax = std::max(m_xmax, x);
        m_ymax = std::max(m_ymax, y);
    }
};