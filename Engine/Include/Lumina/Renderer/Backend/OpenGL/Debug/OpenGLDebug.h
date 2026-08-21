#pragma once

namespace Lumina
{

    class OpenGLDebug
    {
    public:
        static void Initialize();
        static void Shutdown();

        static bool IsSupported();

        static void PushGroup(const char* name);
        static void PopGroup();

        static void LabelObject(
            unsigned int identifier,
            unsigned int object,
            const char* label);

    private:
        static bool s_Initialized;
        static bool s_Supported;
    };

}