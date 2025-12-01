#ifndef WHITTED_H
#define WHITTED_H

#include "shader.h"

class Whitted : public Shader
{
public:
    Whitted();
    Whitted(Vector3D hitColor, Vector3D bgColor_);

    virtual Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    Vector3D hitColor;
};

#endif // WHITTED_H
