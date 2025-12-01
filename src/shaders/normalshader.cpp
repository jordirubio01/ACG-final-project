#include "normalshader.h"
#include "../core/utils.h"

NormalShader::NormalShader() :
    hitColor(Vector3D(1, 0, 0))
{ }

NormalShader::NormalShader(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{ }

Vector3D NormalShader::computeColor(const Ray &r, const std::vector<Shape*> &objList, const std::vector<LightSource*> &lsList) const
{
    //(FILL..)
        
    //if..

    //else...

    Intersection its;
    if (Utils::getClosestIntersection(r, objList, its)) {
        Vector3D n = its.normal;
       
        return (n + Vector3D(1.0, 1.0, 1.0))/2;
    }

    return bgColor;
}
