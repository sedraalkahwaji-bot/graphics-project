#define _CRT_SECURE_NO_WARNINGS
#include "TextureManager.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>

TextureManager gTexMgr;

TextureManager::TextureManager() : initialized(false) {
    for (int i = 0; i < TEX_COUNT; ++i) {
        textures[i] = 0;
    }
}

TextureManager::~TextureManager() {
    if (initialized) {
        glDeleteTextures(TEX_COUNT, textures);
    }
}

GLuint TextureManager::createTextureFromRGB(unsigned char* data, int width, int height) {
    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, width, height, GL_RGB, GL_UNSIGNED_BYTE, data);
    return texID;
}

bool TextureManager::loadBMPInternal(const char* filename, GLuint& outTexID) {
    FILE* file = fopen(filename, "rb");
    if (!file) return false;

    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fclose(file);
        return false;
    }
    if (header[0] != 'B' || header[1] != 'M') {
        fclose(file);
        return false;
    }

    int dataPos   = *(int*)&(header[0x0A]);
    int imageSize = *(int*)&(header[0x22]);
    int width     = *(int*)&(header[0x12]);
    int height    = *(int*)&(header[0x16]);

    if (width <= 0 || height <= 0) {
        fclose(file);
        return false;
    }
    if (imageSize == 0) imageSize = width * height * 3;
    if (dataPos == 0) dataPos = 54;

    unsigned char* data = new unsigned char[imageSize];
    fseek(file, dataPos, SEEK_SET);
    fread(data, 1, imageSize, file);
    fclose(file);

    for (int i = 0; i < width * height * 3; i += 3) {
        unsigned char tmp = data[i];
        data[i] = data[i + 2];
        data[i + 2] = tmp;
    }

    outTexID = createTextureFromRGB(data, width, height);
    delete[] data;
    return true;
}

void TextureManager::generateProceduralTexture(TextureID id) {
    const int W = 128;
    const int H = 128;
    unsigned char* data = new unsigned char[W * H * 3];

    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            int idx = (y * W + x) * 3;
            unsigned char r = 200, g = 200, b = 200;

            int noise = ((x * 37 + y * 91) ^ (x * 13 - y * 53)) & 31;

            switch (id) {
            case TEX_SAND: {
                float wave = sinf((float)x * 0.18f + sinf((float)y * 0.12f) * 1.5f) * 12.0f;
                r = (unsigned char)(215 + (int)wave + (noise / 3) - 6);
                g = (unsigned char)(195 + (int)wave + (noise / 3) - 6);
                b = (unsigned char)(135 + (int)(wave * 0.6f) + (noise / 4));
                break;
            }
            case TEX_ROAD: {
                int stripe = (x > 60 && x < 68 && (y % 32 < 18)) ? 1 : 0;
                if (stripe) {
                    r = 225; g = 215; b = 170;
                } else {
                    r = (unsigned char)(85 + (noise / 2));
                    g = (unsigned char)(95 + (noise / 2));
                    b = (unsigned char)(105 + (noise / 2));
                }
                break;
            }
            case TEX_PINEAPPLE: {
                int d1 = (x + y) % 16;
                int d2 = (x - y + 256) % 16;
                if (d1 < 2 || d2 < 2) {
                    r = 175; g = 95; b = 15;
                } else {
                    int center = abs(d1 - 8) + abs(d2 - 8);
                    r = (unsigned char)(238 - center * 2);
                    g = (unsigned char)(160 - center * 2);
                    b = (unsigned char)(30 + (noise / 4));
                }
                break;
            }
            case TEX_ROCK: {
                int v = 90 + (noise * 2) + (int)(sinf(x * 0.15f) * cosf(y * 0.15f) * 20.0f);
                r = (unsigned char)(v * 0.85f);
                g = (unsigned char)(v * 0.72f);
                b = (unsigned char)(v * 0.65f);
                break;
            }
            case TEX_MOAI: {
                int v = 78 + noise + (int)(sinf(y * 0.25f) * 10.0f);
                r = (unsigned char)(v * 0.75f);
                g = (unsigned char)(v * 0.88f);
                b = (unsigned char)(v * 1.05f);
                break;
            }
            case TEX_WOOD: {
                int plank = y % 16;
                float grain = sinf(x * 0.08f + sinf(y * 0.4f) * 2.0f) * 14.0f;
                if (plank == 0 || plank == 15) {
                    r = 75; g = 45; b = 22;
                } else {
                    r = (unsigned char)(155 + (int)grain + (noise / 4));
                    g = (unsigned char)(102 + (int)(grain * 0.7f) + (noise / 5));
                    b = (unsigned char)(56 + (int)(grain * 0.4f));
                }
                break;
            }
            case TEX_DARK_WOOD: {
                int plank = y % 20;
                float grain = sinf(x * 0.1f + y * 0.2f) * 10.0f;
                if (plank == 0) {
                    r = 45; g = 25; b = 12;
                } else {
                    r = (unsigned char)(105 + (int)grain + (noise / 5));
                    g = (unsigned char)(64 + (int)(grain * 0.6f));
                    b = (unsigned char)(32 + (int)(grain * 0.3f));
                }
                break;
            }
            case TEX_CHECKER: {
                bool white = (((x / 16) + (y / 16)) % 2) == 0;
                if (white) {
                    r = 225; g = 232; b = 230;
                } else {
                    r = 45; g = 135; b = 140;
                }
                break;
            }
            case TEX_CORAL: {
                int spots = ((x % 12 - 6) * (x % 12 - 6) + (y % 12 - 6) * (y % 12 - 6));
                if (spots < 10) {
                    r = 240; g = 115; b = 155;
                } else {
                    r = (unsigned char)(215 + (noise / 2));
                    g = (unsigned char)(75 + (noise / 3));
                    b = (unsigned char)(120 + (noise / 2));
                }
                break;
            }
            case TEX_METAL: {
                bool rivet = ((x % 32 == 4 || x % 32 == 28) && (y % 32 == 4 || y % 32 == 28));
                bool seam  = (x % 32 == 0 || y % 32 == 0);
                if (seam) {
                    r = 65; g = 75; b = 85;
                } else if (rivet) {
                    r = 215; g = 220; b = 225;
                } else {
                    int v = 145 + (int)(sinf(y * 0.3f) * 12.0f) + (noise / 3);
                    r = (unsigned char)v;
                    g = (unsigned char)(v + 6);
                    b = (unsigned char)(v + 15);
                }
                break;
            }
            case TEX_STRIPES: {
                bool red = ((x / 16) % 2) == 0;
                if (red) {
                    r = 220; g = 45; b = 55;
                } else {
                    r = 245; g = 242; b = 230;
                }
                break;
            }
            case TEX_SKY_WATER: {
                float t = (float)y / (float)H; // 0 = bottom, 1 = top
                float ray = 0.5f + 0.5f * sinf(x * 0.24f + y * 0.08f);
                ray = ray * ray * t;
                r = (unsigned char)(10 + t * 55 + ray * 65);
                g = (unsigned char)(70 + t * 115 + ray * 55);
                b = (unsigned char)(120 + t * 105 + ray * 30);
                break;
            }
            default:
                break;
            }

            data[idx]     = r;
            data[idx + 1] = g;
            data[idx + 2] = b;
        }
    }

    textures[id] = createTextureFromRGB(data, W, H);
    delete[] data;
}

void TextureManager::initAll() {
    if (initialized) return;

    const char* filenames[TEX_COUNT] = {
        "textures/sand.bmp",
        "textures/road.bmp",
        "textures/pineapple.bmp",
        "textures/rock.bmp",
        "textures/moai.bmp",
        "textures/wood.bmp",
        "textures/dark_wood.bmp",
        "textures/checker.bmp",
        "textures/coral.bmp",
        "textures/metal.bmp",
        "textures/stripes.bmp",
        "textures/sky_water.bmp"
    };

    for (int i = 0; i < TEX_COUNT; ++i) {
        if (!loadBMPInternal(filenames[i], textures[i])) {
            generateProceduralTexture((TextureID)i);
        }
    }
    initialized = true;
}

void TextureManager::bind(TextureID id) const {
    if (id >= 0 && id < TEX_COUNT) {
        glBindTexture(GL_TEXTURE_2D, textures[id]);
    }
}

GLuint TextureManager::get(TextureID id) const {
    if (id >= 0 && id < TEX_COUNT) {
        return textures[id];
    }
    return 0;
}
