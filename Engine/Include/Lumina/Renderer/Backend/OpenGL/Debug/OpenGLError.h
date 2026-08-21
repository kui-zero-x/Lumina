#pragma once

#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLError
    {
    public:
        static bool CheckShaderCompilation(GLuint shader);

        static bool CheckProgramLink(GLuint program);

        static bool CheckErrors();

        static void ClearErrors();

    private:
        static const char* ErrorToString(GLenum error);
    };

}