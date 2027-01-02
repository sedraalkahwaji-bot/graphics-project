#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include "GLHelpers.h"

enum TextureID {
    TEX_SAND = 0,
    TEX_ROAD,
    TEX_PINEAPPLE,
    TEX_ROCK,
    TEX_MOAI,
    TEX_WOOD,
    TEX_DARK_WOOD,
    TEX_CHECKER,
    TEX_CORAL,
    TEX_METAL,
    TEX_STRIPES,
    TEX_SKY_WATER,
    TEX_COUNT
};

class TextureManager {
private:
    GLuint textures[TEX_COUNT];
    bool initialized;

    GLuint createTextureFromRGB(unsigned char* data, int width, int height);
    bool loadBMPInternal(const char* filename, GLuint& outTexID);
    void generateProceduralTexture(TextureID id);

public:
    TextureManager();
    ~TextureManager();

    void initAll();
    void bind(TextureID id) const;
    GLuint get(TextureID id) const;
};

extern TextureManager gTexMgr;

#endif
