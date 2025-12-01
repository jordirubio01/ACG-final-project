#include "whitted.h"
#include "../core/utils.h"

Whitted::Whitted() :
    hitColor(Vector3D(1, 0, 0))
{
}

Whitted::Whitted(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{
}

Vector3D Whitted::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const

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
            // Loop over all light sources
            for (auto light : lsList) {
                //Compute wi
                Vector3D lightPos = light->sampleLightPosition();
                Vector3D wi = lightPos - point;

                //Incoming radiance from light
                double d = wi.length() - 2.0;
                Vector3D Li = light->getIntensity();

                //Compute Phong reflectance
                Vector3D fr = its.shape->getMaterial().getReflectance(normal, wo, wi.normalized());

                //Is light source visible from point x?
                double maxT = wi.length() - Epsilon;
                Ray rl = Ray(point, wi.normalized());
                rl.minT = Epsilon;
                rl.maxT = maxT;
                double V0 = 1.0;
                if (Utils::hasIntersection(rl, objList)) {

                    V0 = 0.0;
                }

                //Ambient constant * diffuse coefficient
                Vector3D a = 0.175 * its.shape->getMaterial().getDiffuseReflectance();

                //Add contribution
                Lo += a + Li * fr * dot(normal, wi.normalized()) * V0;
            }

        }

        return Lo;

    }

    return bgColor;
}