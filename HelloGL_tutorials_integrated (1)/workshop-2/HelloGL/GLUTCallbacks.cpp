#include "GLUTCallbacks.h"
#include "HelloGL.h"

namespace
{
    HelloGL* helloGL = nullptr;
}

namespace GLUTCallbacks
{
    void Init(HelloGL* gl)
    {
        helloGL = gl;
    }

    void Display()
    {
        if (helloGL)
        {
            helloGL->Display();
        }
    }

    void Timer(int preferredRefresh)
    {
        helloGL->Update();
        glutTimerFunc(preferredRefresh, Timer, preferredRefresh);
    }

    void Keyboard(unsigned char key, int x, int y)
    {
        if (helloGL)
        {
            helloGL->Keyboard(key, x, y);
        }
    }
}