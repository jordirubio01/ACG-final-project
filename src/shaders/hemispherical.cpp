#include "hemispherical.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"
#include <numbers>

Hemispherical::Hemispherical() :
    hitColor(Vector3D(1, 0, 0))
{
}

Hemispherical::Hemispherical(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{
}

Vector3D Hemispherical::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const
{
    Intersection its;
    if (Utils::getClosestIntersection(r, objList, its)) {
        //Compute point and normal of the intersection
        Vector3D point = its.itsPoint;
        Vector3D normal = its.normal;

        //Compute wo
        Vector3D wo = -r.d;

        Vector3D Lo(0.0); // accumulated outgoing light

        if (its.shape->getMaterial().hasSpecular()) {
            Vector3D wr = ((2 * dot(normal, wo) * normal) - wo).normalized();
            Ray r2 = Ray(point, wr);
            Lo = computeColor(r2, objList, lsList);
        }

        else if (its.shape->getMaterial().hasTransmission()) {
            Vector3D orientedNormal = normal;
            double dot1 = dot(orientedNormal, wo);

            //Check direction of refraction
            double ratio = its.shape->getMaterial().getIndexOfRefraction();
            if (dot1 < 0.0) {
                orientedNormal = -orientedNormal;
                dot1 = dot(orientedNormal, wo);
                ratio = 1.0 / ratio;
            }

            double a = 1.0 - dot1 * dot1;
            double ratioSq = ratio * ratio;
            double b = ratioSq * a;

            //Check total internal refraction
            if (b > 1.0) {
                Vector3D wr = (2.0 * dot(orientedNormal, wo) * orientedNormal - wo).normalized();
                Ray reflectedRay(point, wr, r.depth + 1);
                Lo = computeColor(reflectedRay, objList, lsList);
            }
            else {
                double c = std::sqrt(1.0 - b);
                Vector3D wt = ((-ratio * wo) + ((ratio * dot1) - c) * orientedNormal).normalized();

                Ray refractedRay(point, wt, r.depth + 1);
                Lo = computeColor(refractedRay, objList, lsList);
            }
        }

        else if (its.shape->getMaterial().hasDiffuseOrGlossy()) {
            Vector3D Ldir(0.0);
            HemisphericalSampler rnd;
            // Loop over all light sources

            for (int j = 0;j < 256;j++) {
                Vector3D wj = rnd.getSample(normal);

                Ray rj = Ray(point, wj.normalized());

                Intersection itsj;
                if (Utils::getClosestIntersection(rj, objList, itsj)) {
                    if (itsj.shape->getMaterial().isEmissive()) {
                        Vector3D Li = itsj.shape->getMaterial().getEmissiveRadiance();

                        Vector3D fr = its.shape->getMaterial().getReflectance(normal, wo, wj.normalized());
                        double pi = std::numbers::pi;
                        Vector3D temp = (Li * fr * dot(wj, normal)) * (2 * pi);
                        Ldir += temp;


                    }

                }

            }
            Vector3D Ldirt;
            if (its.shape->getMaterial().isEmissive()) {
                Ldirt = Vector3D(1.0);
            }
            else {
                Ldirt = (0.175 * its.shape->getMaterial().getDiffuseReflectance()) + (Ldir / 256);
            }
            Lo += Ldirt;
        }
        return Lo;

    }

    return bgColor;
}