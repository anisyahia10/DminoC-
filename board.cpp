#include "board.hpp"


Board::Board()
    : m_deck(this)   
{
    populate_dominos();
    populate_pieces();
}


void Board::shuffle_dominos()
{
    shuffle_vector(m_dominos);   // mélange
    for (auto& d : m_dominos){
        
        d.angle(90);
    }
             

    populate_pieces();  
      
}



void Board::align_dominos_on_grid()
{
    int spacing = 10;
    int idx = 0;

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 7; ++col) {
            int i = row * 7 + col;
            if ((size_t)i >= m_dominos.size()) break;
            m_dominos[i].xc(60 + col * (DOMINO_SIDE*2 + spacing));
            m_dominos[i].yc(60 + row * (DOMINO_SIDE*2 + spacing));
            idx++;
        }
    }
}

void Board::restart_game()
{
    m_pieces.clear();
    m_pieces.push_back(&m_deck);

    m_dominos_shown_num = 0;
    shuffle_dominos();
  
}



void Board::populate_dominos() {
    m_dominos.clear();
    m_dominos.reserve(28);   


    
    int idx = 0;
    int spacing = 15;



    for (int a = 0; a <= 6; ++a) {
        for (int b = a; b <= 6; ++b) {
            Domino d(this,a, b);

            int col = idx % 7;
            int row = idx / 7;
            
            d.xc( 70 + col * (DOMINO_SIDE*2 + spacing));
            d.yc(70 + row * (DOMINO_SIDE*2 + spacing));

            m_dominos.push_back(d);

            idx++;

            
        }
    }
}




//piece 


void Board::populate_pieces()
{
    m_pieces.clear();

    for (int i = 0; i < m_dominos_shown_num; i++)
        m_pieces.push_back(&m_dominos[i]);

    m_pieces.push_back(&m_deck); // toujours à la fin
}


void Board::reveal_next_domino(double x, double y)
{
    if (m_dominos_shown_num >= (int)m_dominos.size())
        return; // plus rien à tirer

    Domino& d = m_dominos[m_dominos_shown_num];

    d.xc(x);
    d.yc(y);
    d.validated(false);

    m_dominos_shown_num++;

    populate_pieces();
}


void Board::draw_pieces(const Cairo::RefPtr<Cairo::Context>& cr)
{
    for (int i = m_pieces.size() - 1; i >= 0; --i)
        m_pieces[i]->draw(cr);
}

bool Board::find_piece_clicked(double x, double y)
{
    m_piece_num_clicked = -1;

    for (size_t i = 0; i < m_pieces.size(); ++i)
    {
        if (m_pieces[i]->is_clicked(x, y))
        {
            m_piece_num_clicked = i;
            return true;
        }
    }
    return false;
}

void Board::move_piece_to_top(int i)
{
    if (i <= 0 || (size_t) i >= m_pieces.size()) return;

    Piece* p = m_pieces[i];
    m_pieces.erase(m_pieces.begin() + i);
    m_pieces.insert(m_pieces.begin(), p);

    m_piece_num_clicked = 0;
}

void Board::draw_magnetic_grid(const Cairo::RefPtr<Cairo::Context>& cr,
                               int width, int height)
{
    double grid_side = DOMINO_SIDE / 2.0;
    cr->save();
    cr->set_source_rgb(0.9, 0.9, 0.9); // gris clair

    // lignes verticales
    for (double x = 0; x <= width; x += grid_side)
    {
        cr->move_to(x, 0);
        cr->line_to(x, height);
    }

    // lignes horizontales
    for (double y = 0; y <= height; y += grid_side)
    {
        cr->move_to(0, y);
        cr->line_to(width, y);
    }

    cr->stroke();
    cr->restore();
}


bool Board::validate_domino_position(Domino& domino) {

    int validated_count = 0;
    for (auto& d : m_dominos)
        if (d.validated()) validated_count++;

    if (validated_count == 0) return true; 

    
    BoundingBox bbox;
    find_bounding_box(bbox);
    
    std::cout << "Bounding box: xmin=" << bbox.m_xmin
              << " xmax=" << bbox.m_xmax
              << " ymin=" << bbox.m_ymin
              << " ymax=" << bbox.m_ymax << std::endl;


    double step = DOMINO_SIDE / 2.0;
    int gxmin = get_magnet_coord(step, bbox.m_xmin);
    int gymin = get_magnet_coord(step, bbox.m_ymin);
    int gxmax = get_magnet_coord(step, bbox.m_xmax);
    int gymax = get_magnet_coord(step, bbox.m_ymax);


    if (gxmax <= gxmin) { gxmax = gxmin + 1; }
    if (gymax <= gymin) { gymax = gymin + 1; }

    int grid_w = gxmax - gxmin + 1; 
    int grid_h = gymax - gymin + 1;

    Grid2D<int> grid(grid_w, grid_h, -1);

    
    fill_marking_pieces(grid, bbox, gxmin, gymin);

    std::cout << "Grid (" << grid_w << "x" << grid_h << "):\n";
    for (int y = 0; y < grid_h; ++y) {
        for (int x = 0; x < grid_w; ++x) {
            std::cout << std::setw(3) << grid.data(x,y) << " ";
        }
        std::cout << "\n";
    }


    if (!marking_is_empty(grid, bbox, domino, gxmin, gymin)) {
        std::cout << "marking not empty -> invalid\n";
        return false;
    }


    bool ok = check_neighbours(grid, bbox, domino, gxmin, gymin);
    std::cout << "neighbours check -> " << ok << std::endl;
    return ok;
}



void Board::find_bounding_box(BoundingBox &bbox) {
    bool first = true;

    for (auto& d : m_dominos) {
        if (!d.validated()) continue;

        double xmin = d.xb();
        double ymin = d.yb();
        double xmax = d.xb() + d.width();
        double ymax = d.yb() + d.height();

        if (first) {
            bbox.init(xmin, xmax, ymin, ymax);
            first = false;
        } else {
            bbox.update_min(xmin, ymin);
            bbox.update_max(xmax, ymax);
        }
    }

    if (!first) {

        bbox.m_xmin -= DOMINO_SIDE;
        bbox.m_ymin -= DOMINO_SIDE;
        bbox.m_xmax += DOMINO_SIDE;
        bbox.m_ymax += DOMINO_SIDE;
    }
}



void Board::fill_marking_pieces(Grid2D<int>& grid, const BoundingBox& bbox, int gxmin, int gymin)
{
    double step = DOMINO_SIDE / 2.0;
    for (size_t idx = 0; idx < m_dominos.size(); ++idx) {
        Domino& d = m_dominos[idx];
        if (!d.validated()) continue; 


        int gx1 = get_magnet_coord(step, d.xb()) - gxmin;
        int gy1 = get_magnet_coord(step, d.yb()) - gymin;

        int angle = d.angle(); // 0,90,180,270


        int xa = (angle == 180) ? 1 : 0;
        int ya = (angle == 270) ? 1 : 0;
        int xb = (angle == 0)   ? 1 : 0;
        int yb = (angle == 90)  ? 1 : 0;


        int ax = gx1 + xa * 2;
        int ay = gy1 + ya * 2;
        int bx = gx1 + xb * 2;
        int by = gy1 + yb * 2;

        int val_a = d.a();
        int val_b = d.b();


        for (int yy = 0; yy < 2; ++yy)
            for (int xx = 0; xx < 2; ++xx)
                grid.data(ax + xx, ay + yy, val_a);


        for (int yy = 0; yy < 2; ++yy)
            for (int xx = 0; xx < 2; ++xx)
                grid.data(bx + xx, by + yy, val_b);
    }
}


bool Board::marking_is_empty(const Grid2D<int>& grid, const BoundingBox& bbox, Domino& d, int gxmin, int gymin)
{
    double step = DOMINO_SIDE / 2.0;
    int gx1 = get_magnet_coord(step, d.xb()) - gxmin;
    int gy1 = get_magnet_coord(step, d.yb()) - gymin;
    int angle = d.angle();

    int xa = (angle == 180) ? 1 : 0;
    int ya = (angle == 270) ? 1 : 0;
    int xb = (angle == 0)   ? 1 : 0;
    int yb = (angle == 90)  ? 1 : 0;

    int ax = gx1 + xa * 2;
    int ay = gy1 + ya * 2;
    int bx = gx1 + xb * 2;
    int by = gy1 + yb * 2;

    // vérifier 2x2 ax/ay et bx/by sont tous -1
    for (int yy = 0; yy < 2; ++yy)
        for (int xx = 0; xx < 2; ++xx)
            if (grid.data(ax + xx, ay + yy) != -1) return false;

    for (int yy = 0; yy < 2; ++yy)
        for (int xx = 0; xx < 2; ++xx)
            if (grid.data(bx + xx, by + yy) != -1) return false;

    return true;
}

bool Board::check_neighbours(const Grid2D<int>& grid, const BoundingBox& bbox, Domino& d, int gxmin, int gymin)
{
    double step = DOMINO_SIDE / 2.0;
    int gx1 = get_magnet_coord(step, d.xb()) - gxmin;
    int gy1 = get_magnet_coord(step, d.yb()) - gymin;
    int angle = d.angle();

    int xa = (angle == 180) ? 1 : 0;
    int ya = (angle == 270) ? 1 : 0;
    int xb = (angle == 0)   ? 1 : 0;
    int yb = (angle == 90)  ? 1 : 0;

    int ax = gx1 + xa * 2;
    int ay = gy1 + ya * 2;
    int bx = gx1 + xb * 2;
    int by = gy1 + yb * 2;

    int val_a = d.a();
    int val_b = d.b();

    

    auto count_matching_neighbors = [&](int square_x, int square_y, int expected_val) -> int {
        int cnt = 0;
        
        for (int yy = -1; yy <= 2; ++yy) {
            for (int xx = -1; xx <= 2; ++xx) {
               
                if (xx >= 0 && xx < 2 && yy >= 0 && yy < 2) continue;
                int nx = square_x + xx;
                int ny = square_y + yy;
                int v = grid.data(nx, ny);
                if (v == expected_val) ++cnt;
            }
        }
        return cnt;
    };


    for (int yy = -1; yy <= 2; ++yy)
        for (int xx = -1; xx <= 2; ++xx) {
            if (xx >= 0 && xx < 2 && yy >= 0 && yy < 2) continue; 
            int nx = ax + xx;
            int ny = ay + yy;
            int v = grid.data(nx, ny);
            if (v != -1 && v != val_a && v != val_b) { 
                return false;
            }
        }


    for (int yy = -1; yy <= 2; ++yy)
        for (int xx = -1; xx <= 2; ++xx) {
            if (xx >= 0 && xx < 2 && yy >= 0 && yy < 2) continue;
            int nx = bx + xx;
            int ny = by + yy;
            int v = grid.data(nx, ny);
            if (v != -1 && v != val_b && v != val_a) {
                return false;
            }
        }

    int n1 = count_matching_neighbors(ax, ay, val_a);
    int n2 = count_matching_neighbors(bx, by, val_b);

    return (n1 + n2) == 2;
}
