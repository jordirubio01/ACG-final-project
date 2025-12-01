#ifndef PUREPATH_H
#define PUREPATH_H

#include "shader.h"

class PurePath : public Shader {
public:
    PurePath();
    PurePath(Vector3D hitColor_, Vector3D bgColor_);

    Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const override;

private:
    Vector3D path(const Ray& r,
        const std::vector<Shape*>& objList,
        int depth) const;

    static const int MAX_DEPTH = 5;
    static const int SAMPLES_PER_PIXEL = 256;
    Vector3D hitColor;
};

#endif
