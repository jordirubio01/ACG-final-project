#ifndef NEXTEVENTESTIMATION_H
#define NEXTEVENTESTIMATION_H

#include "shader.h"
#include "../core/intersection.h"

class NextEventEstimation : public Shader {
public:
    NextEventEstimation();
    NextEventEstimation(Vector3D hitColor_, Vector3D bgColor_);

    Vector3D computeColor(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const override;

private:
    Vector3D radiance(const Ray& r,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList,
        int depth,
        bool fromSpecular) const;

    Vector3D computeDirectRadiance(const Intersection& its,
        const Vector3D& wo,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList) const;

    Vector3D computeIndirectRadiance(const Intersection& its,
        const Vector3D& wo,
        const std::vector<Shape*>& objList,
        const std::vector<LightSource*>& lsList,
        int depth) const;

    static const int MAX_DEPTH = 5;
    static const int SAMPLES_PER_PIXEL = 4096;
    Vector3D hitColor;
};

#endif
