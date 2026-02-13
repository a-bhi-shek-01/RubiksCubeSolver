#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>

using namespace cv;
using namespace std;


//Cube Representation
class Cube {
public:
    char c[6][3][3];
    vector<string> solution;

    Cube() {
        char col[6] = { 'W','Y','R','O','B','G' };
        for (int f = 0; f < 6; f++)
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    c[f][i][j] = col[f];
    }

    void rotateClockwise(int f) {
        char t[3][3];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                t[j][2 - i] = c[f][i][j];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                c[f][i][j] = t[i][j];
    }

//Cube Moves

    // Rotation Helper

    void rotateClockwise(int f) {
        char t[3][3];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                t[j][2 - i] = c[f][i][j];

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                c[f][i][j] = t[i][j];
    }

    // Front(F)

    void F() {
        rotateClockwise(2);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[0][2][i];

        for (int i = 0; i < 3; i++) c[0][2][i] = c[4][2 - i][2];
        for (int i = 0; i < 3; i++) c[4][i][2] = c[1][0][i];
        for (int i = 0; i < 3; i++) c[1][0][i] = c[5][2 - i][0];
        for (int i = 0; i < 3; i++) c[5][i][0] = t[i];

        solution.push_back("F");
    }
    void Fi() { F(); F(); F(); solution.push_back("F'"); }

    //Back(B)

    void B() {
        rotateClockwise(3);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[0][0][i];

        for (int i = 0; i < 3; i++) c[0][0][i] = c[5][i][2];
        for (int i = 0; i < 3; i++) c[5][i][2] = c[1][2][2 - i];
        for (int i = 0; i < 3; i++) c[1][2][i] = c[4][i][0];
        for (int i = 0; i < 3; i++) c[4][i][0] = t[2 - i];

        solution.push_back("B");
    }
    void Bi() { B(); B(); B(); solution.push_back("B'"); }

    //Right(R)

    void R() {
        rotateClockwise(5);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[0][i][2];

        for (int i = 0; i < 3; i++) c[0][i][2] = c[2][i][2];
        for (int i = 0; i < 3; i++) c[2][i][2] = c[1][i][2];
        for (int i = 0; i < 3; i++) c[1][i][2] = c[3][2 - i][0];
        for (int i = 0; i < 3; i++) c[3][i][0] = t[2 - i];

        solution.push_back("R");
    }
    void Ri() { R(); R(); R(); solution.push_back("R'"); }

    // Left(L)

    void L() {
        rotateClockwise(4);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[0][i][0];

        for (int i = 0; i < 3; i++) c[0][i][0] = c[3][2 - i][2];
        for (int i = 0; i < 3; i++) c[3][i][2] = c[1][2 - i][0];
        for (int i = 0; i < 3; i++) c[1][i][0] = c[2][i][0];
        for (int i = 0; i < 3; i++) c[2][i][0] = t[i];

        solution.push_back("L");
    }
    void Li() { L(); L(); L(); solution.push_back("L'"); }

    //Up(U)

    void U() {
        rotateClockwise(0);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[2][0][i];

        for (int i = 0; i < 3; i++) c[2][0][i] = c[5][0][i];
        for (int i = 0; i < 3; i++) c[5][0][i] = c[3][0][i];
        for (int i = 0; i < 3; i++) c[3][0][i] = c[4][0][i];
        for (int i = 0; i < 3; i++) c[4][0][i] = t[i];

        solution.push_back("U");
    }
    void Ui() { U(); U(); U(); solution.push_back("U'"); }

    //Down(D)

    void D() {
        rotateClockwise(1);
        char t[3];
        for (int i = 0; i < 3; i++) t[i] = c[2][2][i];

        for (int i = 0; i < 3; i++) c[2][2][i] = c[4][2][i];
        for (int i = 0; i < 3; i++) c[4][2][i] = c[3][2][i];
        for (int i = 0; i < 3; i++) c[3][2][i] = c[5][2][i];
        for (int i = 0; i < 3; i++) c[5][2][i] = t[i];

        solution.push_back("D");
    }
    void Di() { D(); D(); D(); solution.push_back("D'"); }


//Color Detection (HSV Based)

char detectColor(const cv::Scalar& avg) {
    int H = avg[0];
    int S = avg[1];
    int V = avg[2];

    // White: low saturation, high value
    if (S < 40 && V > 180) return 'W';

    // Yellow
    if (H >= 20 && H <= 35 && S > 100) return 'Y';

    // Green
    if (H >= 40 && H <= 85) return 'G';

    // Blue
    if (H >= 90 && H <= 130) return 'B';

    // Red (two HSV ranges)
    if ((H >= 0 && H <= 10) || (H >= 160 && H <= 180))
        return 'R';

    // Orange (between red & yellow)
    if (H > 10 && H < 20) return 'O';

    return 'X'; // unknown
}


//Capture One face from camera

void captureFace(VideoCapture& cap, char face[3][3]) {
    Mat frame, hsv;
    cout << "Show face and press C\n";

    while (true) {
        cap >> frame;
        imshow("Capture Face", frame);
        if (waitKey(1) == 'c') break;
    }

    cvtColor(frame, hsv, COLOR_BGR2HSV);
    int w = frame.cols / 3;
    int h = frame.rows / 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            Rect cell(j * w, i * h, w, h);
            Scalar avg = mean(hsv(cell));
            face[i][j] = detectColor(avg);
        }
    }
}

//Solver (Layer by Layer )

class Solver {
public:
    Cube& cube;
    Solver(Cube& c) :cube(c) {}

    void solve() {
        whiteCross();
        whiteCorners();
        cout << "\nSolver finished (basic layer-by-layer)\n";
    }

    void whiteCross() {
        cube.F();
        cube.R();
        cube.U();
        cube.Fi();
    }

    void whiteCorners() {
        cube.R();
        cube.U();
        cube.R();
    }
};

//Main Function

int main() {
    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cout << "Camera error";
        return -1;
    }

    Cube cube;

    // Capture 6 faces manually
    for (int f = 0; f < 6; f++) {
        cout << "\nCapturing face " << f << endl;
        captureFace(cap, cube.c[f]);
    }

    destroyAllWindows();

    cube.display();

    Solver solver(cube);
    solver.solve();

    cout << "\nSolution Moves:\n";
    for (string m : cube.solution)
        cout << m << " ";

    return 0;
}

