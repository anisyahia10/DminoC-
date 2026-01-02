#pragma once
#include <vector>
#include <cstdlib>  // pour rand()

template <typename T>
void shuffle_vector(std::vector<T>& v)
{
    std::vector<T> tmp = v;  // copie
    v.clear();                

    while (!tmp.empty()) {
        int idx = rand() % tmp.size();  
        v.push_back(tmp[idx]);          
        tmp.erase(tmp.begin() + idx);   
    }
}

template <typename T>
class Grid2D {
private:
    std::vector<T> m_data;
    int m_width;
    int m_height;
    T m_empty;
    
public:
    Grid2D(int width, int height, T empty) 
        : m_data(), m_width(width), m_height(height), m_empty(empty)
    {
        if (width < 0) width = 0;
        if (height < 0) height = 0;
        m_data.assign(m_width * m_height, m_empty);
    }

    bool check_coordinates(int x, int y) const {
        return x >= 0 && y >= 0 && x < m_width && y < m_height;
    }

    int width() const { return m_width; }
    int height() const { return m_height; }

    T data(int x, int y) const {
        if (!check_coordinates(x,y)) return m_empty;
        return m_data[y * m_width + x];
    }

    void data(int x, int y, T value) {
        if (!check_coordinates(x,y)) return;
        m_data[y * m_width + x] = value;
    }
};



