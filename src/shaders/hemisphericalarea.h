#ifndef HEMISPHERICALAREA_H
#define HEMISPHERICALAREA_H

#include "shader.h"

class HemisphericalArea : public Shader
{
public:
    HemisphericalArea();
    HemisphericalArea(Vector3D hitColor, Vector3D bgColor_);

    virtual Vector3D computeColor(const Ray &r,
                             const std::vector<Shape*> &objList,
                             const std::vector<LightSource*> &lsList) const;

    virtual Vector3D computeSSS(const Vector3D& point, const Vector3D& wo, const Vector3D& y, const Vector3D& normal, const Vector3D& wj, const std::vector<Shape*>& objList, const LightSource& light, const Material* material) const;

    Vector3D hitColor;

    Material* blood = new Phong(Vector3D(0.470588235, 0.0, 0.0), Vector3D(0, 0, 0), 0);
};

#endif // HEMISPHERICALAREA_H
