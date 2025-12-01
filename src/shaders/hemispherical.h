#ifndef HEMISPHERICAL_H
#define HEMISPHERICAL_H

#include "shader.h"

class Hemispherical : public Shader
{
public:
    Hemispherical();
    Hemispherical(Vector3D hitColor, Vector3D bgColor_);

    virtual Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    Vector3D hitColor;
};

#endif // HEMISPHERICAL_H
