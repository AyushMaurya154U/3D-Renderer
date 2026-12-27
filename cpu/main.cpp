#include <cmath>
#include "tgaimage.h"
#include "geometry.h"
#include <cstdlib>  // std::srand(), std::rand()
#include <ctime>    // std::time()
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>


using namespace std;

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};


class Model{
    std::vector<vec3> verts;
    std::vector<vec3> faces;

public:
    Model(const std::string filename){
        std::ifstream file(filename);
        std::string line;

        if (!file.is_open()) {
            throw std::runtime_error("Could not open OBJ file");
        }

        while (std::getline(file,line)){
            std::stringstream ss(line);
            std::string type;

            ss >> type;


            if (type == "v"){
                vec3 v;
                ss >> v.x >> v.y >> v.z;

                verts.push_back(v);

            }
            else if(type == "f"){
                std::string a,b,c;

                ss >> a >> b >> c;
                
                auto getIndex = [](const std::string &s){
                    return std::stoi(s.substr(0,s.find("/"))) - 1;
                };

                vec3 f;
                f.x = getIndex(a);
                f.y = getIndex(b);
                f.z = getIndex(c);

                faces.push_back(f);
            }
        }
        
    }

    int nverts() const {
        return verts.size();
    }

    int nfaces() const {
        return faces.size();
    }

    vec3 vert(int i) const {
        return verts[i];
    }

    vec3 face(int i) const {
        return faces[i];
    }
};


void line(int ax, int ay, int bx, int by, TGAColor color, TGAImage &framebuffer) {
    bool steep = std::abs(ax-bx) < std::abs(ay-by);
    if (steep) { // if the line is steep, we transpose the image
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax>bx) { // make it left−to−right
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    int y = ay;
    int ierror = 0;
    for (int x=ax; x<=bx; x++) {
        if (steep) // if transposed, de−transpose
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        ierror += 2 * std::abs(by-ay);
        y += (by > ay ? 1 : -1) * (ierror > bx - ax);
        ierror -= 2 * (bx-ax)   * (ierror > bx - ax);
    }
}

int main(int argc, char** argv) {
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}

