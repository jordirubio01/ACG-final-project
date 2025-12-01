#include "purepath.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"
#include <numbers>

PurePath::PurePath() :
    hitColor(Vector3D(1, 0, 0))
{
}

PurePath::PurePath(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{
}

Vector3D PurePath::path(const Ray& r,
    const std::vector<Shape*>& objList,
    int depth) const
{
    Intersection its;
    if (!Utils::getClosestIntersection(r, objList, its))
        return bgColor;

    Vector3D point = its.itsPoint;
    Vector3D normal = its.normal;
    Vector3D wo = -r.d;

    Vector3D Lo(0.0);

    if (its.shape->getMaterial().isEmissive())
        Lo += its.shape->getMaterial().getEmissiveRadiance();

    if (depth >= MAX_DEPTH)
        return Lo;

    if (its.shape->getMaterial().hasSpecular()) {
        Vector3D wr = ((2 * dot(normal, wo) * normal) - wo).normalized();
        return Lo + path(Ray(point, wr, r.depth + 1), objList, depth + 1);
    }

    if (its.shape->getMaterial().hasTransmission()) {
        Vector3D orientedNormal = normal;
        double dot1 = dot(orientedNormal, wo);
        double eta = its.shape->getMaterial().getIndexOfRefraction();

        if (dot1 < 0.0) {
            orientedNormal = -orientedNormal;
            dot1 = dot(orientedNormal, wo);
            eta = 1.0 / eta;
        }

        double k = 1.0 - eta * eta * (1.0 - dot1 * dot1);
        if (k < 0.0) {
            Vector3D wr = (2 * dot(orientedNormal, wo) * orientedNormal - wo).normalized();
            return Lo + path(Ray(point, wr, r.depth + 1), objList, depth + 1);
        }

        Vector3D wt = (-eta * wo + (eta * dot1 - sqrt(k)) * orientedNormal).normalized();
        return Lo + path(Ray(point, wt, r.depth + 1), objList, depth + 1);
    }

    HemisphericalSampler sampler;
    Vector3D wi = sampler.getSample(normal);
    double pdf = 1.0 / (2.0 * std::numbers::pi);

    Vector3D fr = its.shape->getMaterial().getReflectance(normal, wo, wi);
    double cosTerm = std::max(0.0, dot(wi, normal));

    Vector3D Li = path(Ray(point, wi, r.depth + 1), objList, depth + 1);

    Lo += Li * fr * (cosTerm / pdf);
    return Lo;
}

Vector3D PurePath::computeColor(const Ray& r,
    const std::vector<Shape*>& objList,
    const std::vector<LightSource*>& lsList) const
{
    Vector3D accumulatedRadiance(0.0);
    for (int i = 0; i < SAMPLES_PER_PIXEL; ++i) {
        accumulatedRadiance += path(r, objList, 0);
    }

    return accumulatedRadiance / static_cast<double>(SAMPLES_PER_PIXEL);
}
