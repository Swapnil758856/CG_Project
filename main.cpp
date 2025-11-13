#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <math.h>

using namespace std;

// Planet class to encapsulate planet properties
class Planet {
public:
    int xRadius, yRadius;     // Orbit dimensions
    int size;                 // Planet size
    int color;                // Planet color
    int position;             // Current position on orbit
    int speed;                // Orbital speed
    int x[60], y[60];         // Pre-calculated positions
    string name;              // Planet name
    
    // Constructor
    Planet(int xRad, int yRad, int sz, int clr, int pos, int spd, string nm) {
        xRadius = xRad;
        yRadius = yRad;
        size = sz;
        color = clr;
        position = pos;
        speed = spd;
        name = nm;
    }
    
    // Calculate orbit positions using trigonometry
    void calculateOrbit(int midx, int midy) {
        int j = 0;
        for (int i = 360; i > 0; i -= 6) {
            x[j] = midx - (xRadius * cos((i * 3.14159) / 180));
            y[j++] = midy - (yRadius * sin((i * 3.14159) / 180));
        }
    }
    
    // Draw the planet at current position
    void draw() {
        setcolor(color);
        setfillstyle(SOLID_FILL, color);
        pieslice(x[position], y[position], 0, 360, size);
    }
    
    // Update planet position
    void updatePosition() {
        position -= speed;
        if (position < 0) {
            position = 59;
        }
    }
    
    // Draw orbit path
    void drawOrbit(int midx, int midy) {
        setcolor(DARKGRAY);
        ellipse(midx, midy, 0, 360, xRadius, yRadius);
    }
};

// Solar System class to manage all planets
class SolarSystem {
private:
    int midx, midy;           // Center coordinates
    Planet* planets[8];       // Array of planet pointers
    int numPlanets;
    
public:
    // Constructor
    SolarSystem(int centerX, int centerY) {
        midx = centerX;
        midy = centerY;
        numPlanets = 8;
        
        // Initialize all 8 planets with different properties
        // Format: xRadius, yRadius, size, color, starting position, speed, name
        planets[0] = new Planet(60, 30, 3, LIGHTGRAY, 0, 5, "Mercury");
        planets[1] = new Planet(90, 45, 4, YELLOW, 7, 4, "Venus");
        planets[2] = new Planet(120, 60, 5, BLUE, 14, 3, "Earth");
        planets[3] = new Planet(150, 75, 4, RED, 21, 2, "Mars");
        planets[4] = new Planet(200, 100, 8, BROWN, 28, 2, "Jupiter");
        planets[5] = new Planet(250, 125, 7, LIGHTMAGENTA, 35, 1, "Saturn");
        planets[6] = new Planet(290, 145, 6, LIGHTCYAN, 42, 1, "Uranus");
        planets[7] = new Planet(330, 165, 6, LIGHTBLUE, 49, 1, "Neptune");
        
        // Pre-calculate orbits for all planets
        for (int i = 0; i < numPlanets; i++) {
            planets[i]->calculateOrbit(midx, midy);
        }
    }
    
    // Draw the Sun
    void drawSun() {
        setcolor(YELLOW);
        setfillstyle(SOLID_FILL, YELLOW);
        circle(midx, midy, 25);
        floodfill(midx, midy, YELLOW);
        
        // Add glow effect
        setcolor(LIGHTRED);
        circle(midx, midy, 27);
    }
    
    // Draw all orbits
    void drawOrbits() {
        for (int i = 0; i < numPlanets; i++) {
            planets[i]->drawOrbit(midx, midy);
        }
    }
    
    // Draw all planets
    void drawPlanets() {
        for (int i = 0; i < numPlanets; i++) {
            planets[i]->draw();
        }
    }
    
    // Update all planet positions
    void updatePlanets() {
        for (int i = 0; i < numPlanets; i++) {
            planets[i]->updatePosition();
        }
    }
    
    // Display title
    void displayTitle() {
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(10, 10, "Solar System Simulation");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(10, 30, "Press any key to exit");
    }
    
    // Destructor
    ~SolarSystem() {
        for (int i = 0; i < numPlanets; i++) {
            delete planets[i];
        }
    }
};

int main() {
    int gdriver = DETECT, gmode;
    
    // Initialize graphics mode
    initgraph(&gdriver, &gmode, "C:\\TURBOC3\\BGI");
    
    int err = graphresult();
    if (err != grOk) {
        cout << "Graphics Error: " << grapherrormsg(err) << endl;
        return 0;
    }
    
    // Get screen dimensions
    int screenWidth = getmaxx();
    int screenHeight = getmaxy();
    
    // Create solar system at center of screen
    SolarSystem solarSystem(screenWidth / 2, screenHeight / 2);
    
    // Animation loop
    while (!kbhit()) {
        cleardevice();
        
        // Display title
        solarSystem.displayTitle();
        
        // Draw all components
        solarSystem.drawOrbits();
        solarSystem.drawSun();
        solarSystem.drawPlanets();
        
        // Update planet positions
        solarSystem.updatePlanets();
        
        // Control animation speed
        delay(80);
    }
    
    closegraph();
    return 0;
}
