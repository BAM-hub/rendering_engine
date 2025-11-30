#include <iostream>
using namespace std;
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <unistd.h>
#include <string>
#include <sstream>
#include <X11/Xft/Xft.h>
#include <cstring>

pair<int, int> getXftStringLength(const XftChar8 *str)
{
    int bytes = 0;
    int chars = 0;
    const unsigned char *s = (const unsigned char *)str;

    while (*s)
    {
        bytes++;
        if ((*s & 0xC0) != 0x80) // start of UTF-8 code point
            chars++;
        s++;
    }

    return {bytes, chars};
}

void drawText(Display *display, Drawable window, char *text)
{
    float defaultLineHeight = 1.2;
    int defaultFontSize = 30;
    // string fontFamiliy = "Helvetica-";
    const string fontTemplate = "Helvetica-" + to_string(defaultFontSize);

    // get default screen
    int screen = DefaultScreen(display);

    // init xft
    XftDraw *xftDraw = XftDrawCreate(display, window,
                                     DefaultVisual(display, screen),
                                     DefaultColormap(display, screen));
    XftFont *xftFont = XftFontOpenName(display, screen, fontTemplate.c_str());
    XftColor xftColor;
    XftColorAllocName(display, DefaultVisual(display, screen),
                      DefaultColormap(display, screen),
                      "black", &xftColor);

    // start drawing text
    istringstream stringStream(reinterpret_cast<const char *>(text));
    string line;
    int currentY = 50;

    while (getline(stringStream, line))
    {
        const XftChar8 *stringToDraw = reinterpret_cast<const XftChar8 *>(line.c_str());
        auto [byteLen, charLen] = getXftStringLength(stringToDraw);

        XftDrawStringUtf8(xftDraw, &xftColor, xftFont,
                          50, currentY,
                          stringToDraw, charLen);

        currentY += defaultFontSize * defaultLineHeight;
    }
}

int main()
{
    Display *display = XOpenDisplay(nullptr);
    if (!display)
        return -1;

    int screen = DefaultScreen(display);
    Window root = RootWindow(display, screen);

    Window window = XCreateSimpleWindow(
        display, root,
        100, 100, 800, 600, 1,
        BlackPixel(display, screen),
        WhitePixel(display, screen));

    XSelectInput(display, window, ExposureMask | KeyPressMask | StructureNotifyMask);

    XMapWindow(display, window);

    GC gc = XCreateGC(display, window, 0, nullptr);
    XSetForeground(display, gc, BlackPixel(display, screen));

    XEvent event;

    bool fontDrawn = false;
    bool running = true;
    while (running)
    {
        XNextEvent(display, &event);

        if (event.type == Expose)
        {
            drawText(display, window, "Hello, Xffffffffft!\nnewline");
        }
        else if (event.type == KeyPress)
        {
            running = false;
        }
        else if (event.type == ConfigureNotify)
        {
            int newWidth = event.xconfigure.width;
            int newHeight = event.xconfigure.height;
            cout << "New size: " << newWidth << "x" << newHeight << "\n";
        }
    }

    XFreeGC(display, gc);
    XDestroyWindow(display, window);
    XCloseDisplay(display);

    return 0;
}
