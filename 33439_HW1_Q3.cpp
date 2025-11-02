#include <iostream>
#include <cmath>
using namespace std;

int main() {
    constexpr int W = 80; // width
    constexpr int H = 20; // height

    double xmin, xmax;
    cout<<"Enter range (min and max): ";
    if (!(cin >> xmin >> xmax)) return 0;
    if (xmin == xmax) return 0;
    xmin *=M_PI;
    xmax *=M_PI;
    // 2D char array for grid
    char grid[H + 1][W + 1];

    // Initialize with spaces
    for (int r = 0; r <= H; ++r)
        for (int c = 0; c <= W; ++c)
            grid[r][c] = ' ';

    // Axis positions
    int axisRow = H / 2;
    int axisCol = W / 2;

    // Draw axes
    for (int c = 0; c <= W; ++c) grid[axisRow][c] = '-';
    for (int r = 0; r <= H; ++r) grid[r][axisCol] = '|';
    grid[axisRow][axisCol] = '+';

    // Plot sine wave
    for (int j = 0; j <= W; ++j) {
        double x = (xmax- xmin)*j / W;
        double y = sin(x);
        int grid_y=((y+1.0)/2.0)*H;
        if(grid_y>=0 && grid_y<=H){
            grid[H - grid_y][j] = '*';
        }
    }

    // Print grid
    for (int r = 0; r <= H; ++r) {
        for (int c = 0; c <= W; ++c) cout << grid[r][c];
        cout << '\n';
    }
    return 0;
}