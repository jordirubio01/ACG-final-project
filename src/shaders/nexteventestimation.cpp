#include "nexteventestimation.h"

#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"
#include "../lightsources/arealightsource.h"
#include <algorithm>
#include <cmath>
#include <numbers>

NextEventEstimation::NextEventEstimation() :
    hitColor(Vector3D(1, 0, 0))
{
}

NextEventEstimation::NextEventEstimation(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{
}

Vector3D NextEventEstimation::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const
{
    Vector3D accumulatedRadiance(0.0);
    for (int i = 0; i < SAMPLES_PER_PIXEL; ++i) {
        accumulatedRadiance += radiance(r, objList, lsList, 0, false);
    }

    return accumulatedRadiance / static_cast<double>(SAMPLES_PER_PIXEL);
}

Vector3D NextEventEstimation::radiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList, int depth, bool fromSpecular) const
{
    Intersection its;
    if (!Utils::getClosestIntersection(r, objList, its))
        return bgColor;

    const Material& material = its.shape->getMaterial();
    if (material.isEmissive()) {
        if (depth == 0 || fromSpecular)
            return material.getEmissiveRadiance();
        return Vector3D(0.0);
    }

    if (depth >= MAX_DEPTH)
        return Vector3D(0.0);

    const Vector3D& point = its.itsPoint;
    const Vector3D& normal = its.normal;
    const Vector3D wo = -r.d;

    if (material.hasSpecular()) {
        Vector3D wr = ((2.0 * dot(normal, wo) * normal) - wo).normalized();
        Ray reflectedRay(point, wr, depth + 1, Epsilon, INFINITY);
        return radiance(reflectedRay, objList, lsList, depth + 1, true);
    }

    if (material.hasTransmission()) {
        Vector3D orientedNormal = normal;
        double cosWo = dot(orientedNormal, wo);
        double eta = material.getIndexOfRefraction();

        if (cosWo < 0.0) {
            orientedNormal = -orientedNormal;
            cosWo = dot(orientedNormal, wo);
            eta = 1.0 / eta;
        }

        double sin2 = 1.0 - cosWo * cosWo;
        double k = 1.0 - eta * eta * sin2;

        if (k < 0.0) {
            Vector3D wr = (2.0 * dot(orientedNormal, wo) * orientedNormal - wo).normalized();
            Ray reflectedRay(point, wr, depth + 1, Epsilon, INFINITY);
            return radiance(reflectedRay, objList, lsList, depth + 1, true);
        }

        Vector3D wt = (-eta * wo + (eta * cosWo - std::sqrt(k)) * orientedNormal).normalized();
        Ray refractedRay(point, wt, depth + 1, Epsilon, INFINITY);
        return radiance(refractedRay, objList, lsList, depth + 1, true);

    }
    Vector3D Lo(0.0);
    Lo += computeDirectRadiance(its, wo, objList, lsList);
    Lo += computeIndirectRadiance(its, wo, objList, lsList, depth);

    return Lo;
}

Vector3D NextEventEstimation::computeDirectRadiance(const Intersection& its,
    const Vector3D& wo,
    const std::vector<Shape*>& objList,
    const std::vector<LightSource*>& lsList) const
{
    const Material& material = its.shape->getMaterial();
    if (!material.hasDiffuseOrGlossy())
        return Vector3D(0.0);

    const Vector3D& point = its.itsPoint;
    const Vector3D& normal = its.normal;

    Vector3D Ldir(0.0);

    for (const LightSource* light : lsList) {
        const AreaLightSource* areaLight = dynamic_cast<const AreaLightSource*>(light);
        if (!areaLight)
            continue;

        const double area = areaLight->getArea();
        if (area <= 0.0)
            continue;

        Vector3D y = areaLight->sampleLightPosition();
        Vector3D toLight = y - point;
        double distanceSquared = toLight.lengthSq();
        if (distanceSquared <= 0.0)
            continue;

        double distance = std::sqrt(distanceSquared);
        if (distance <= Epsilon)
            continue;
        Vector3D wi = toLight / distance;

        double cosSurface = std::max(0.0, dot(normal, wi));
        if (cosSurface <= 0.0)
            continue;

        double cosLight = std::max(0.0, dot(-wi, areaLight->getNormal()));
        if (cosLight <= 0.0)
            continue;

        Ray shadowRay(point, wi, 0, Epsilon, distance - Epsilon);

        if (Utils::hasIntersection(shadowRay, objList))
            continue;

        Vector3D Le = areaLight->getIntensity();
        Vector3D fr = material.getReflectance(normal, wo, wi);
        double geometry = (cosSurface * cosLight) / distanceSquared;
        double pdf = 1.0 / area;

        Ldir += Le * fr * (geometry / pdf);
    }

    return Ldir;
}

Vector3D NextEventEstimation::computeIndirectRadiance(const Intersection& its,
    const Vector3D& wo,
    const std::vector<Shape*>& objList,
    const std::vector<LightSource*>& lsList,
    int depth) const
{
    if (depth + 1 >= MAX_DEPTH)
        return Vector3D(0.0);

    const Material& material = its.shape->getMaterial();
    if (!material.hasDiffuseOrGlossy())
        return Vector3D(0.0);

    const Vector3D& normal = its.normal;
    const Vector3D& point = its.itsPoint;

    HemisphericalSampler sampler;
    Vector3D wi = sampler.getSample(normal);
    double pdf = 1.0 / (2.0 * std::numbers::pi);

    double cosTerm = std::max(0.0, dot(normal, wi));
    if (cosTerm <= 0.0)
        return Vector3D(0.0);

    Ray newRay(point, wi, depth + 1, Epsilon, INFINITY);
    Vector3D Li = radiance(newRay, objList, lsList, depth + 1, false);
    Vector3D fr = material.getReflectance(normal, wo, wi);

    return Li * fr * (cosTerm / pdf);
}