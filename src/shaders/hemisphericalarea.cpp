#include "hemisphericalarea.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"
#include <numbers>
#include <random>

HemisphericalArea::HemisphericalArea() :
    hitColor(Vector3D(1, 0, 0))
{ }

HemisphericalArea::HemisphericalArea(Vector3D hitColor_, Vector3D bgColor_) :
    Shader(bgColor_), hitColor(hitColor_)
{ }

Vector3D HemisphericalArea::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const
{
    Intersection its;
    if (Utils::getClosestIntersection(r, objList, its)) {
        //Compute point and normal of the intersection
        Vector3D point = its.itsPoint;
        Vector3D normal = its.normal;

        //Compute wo
        Vector3D wo = -r.d;

        Vector3D Lo = its.shape->getMaterial().getEmissiveRadiance(); // accumulated outgoing light
        for (auto light : lsList) {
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
                

                for (int j = 0;j < 256;j++) {
                    Vector3D y = light->sampleLightPosition();
                    Vector3D wj = y - point;
                    double maxT = wj.length() - Epsilon;
                    Ray rj = Ray(y, -wj.normalized());
                    rj.maxT = maxT;
                    if (!Utils::hasIntersection(rj, objList)) {
                        Vector3D Li = light->getIntensity();
                        Vector3D fr = its.shape->getMaterial().getReflectance(normal, wo, wj.normalized());
                        double area = light->getArea();
                        Vector3D normaly = light->getNormal();
                        double g = (dot(normal, wj.normalized()) * dot(-wj.normalized(), normaly)) / wj.lengthSq();
                        Vector3D temp = Li * fr * g* area;
                        Ldir += temp;
                    }

                }
                Vector3D Ldirt;
                Ldirt = (0.17 * its.shape->getMaterial().getDiffuseReflectance()) + (Ldir / 256);
                
                Lo += Ldirt;
            }

            else if (its.shape->getMaterial().hasSubsurfaceScattering()) {
                Vector3D Ldir(0.0);
                Vector3D LSSS(0.0);


                for (int j = 0;j < 256;j++) {
                    Vector3D y = light->sampleLightPosition();
                    Vector3D wj = y - point;
                    double maxT = wj.length() - Epsilon;
                    Ray rj = Ray(y, -wj.normalized());
                    rj.maxT = maxT;
                    if (!Utils::hasIntersection(rj, objList)) {
                        Vector3D Li = light->getIntensity();
                        Vector3D fr = its.shape->getMaterial().getReflectance(normal, wo, wj.normalized());
                        double area = light->getArea();
                        Vector3D normaly = light->getNormal();
                        double g = (dot(normal, wj.normalized()) * dot(-wj.normalized(), normaly)) / wj.lengthSq();
                        Vector3D temp = Li * fr * g * area;
                        Ldir += temp;
                    }

                    //Calculate the SSS color for each point of the light
                    Vector3D LSSS_temp = computeSSS(point, wo, y, normal, wj, objList, *light, &its.shape->getMaterial());
                    LSSS += LSSS_temp;
                }
                Vector3D Ldirt;
                // Ambient light + Direct light
                Ldirt = (0.3  * its.shape->getMaterial().getDiffuseReflectance()) + (Ldir / 256);
                
                Lo += Ldirt + (LSSS/256);
            }
        }
        return Lo;

    }

    return bgColor;
}

Vector3D HemisphericalArea::computeSSS(const Vector3D& point, const Vector3D& wo, const Vector3D& y, const Vector3D& normal,
    const Vector3D& wj, const std::vector<Shape*>& objList, const LightSource& light, const Material* material) const
{
    //Coefficient
    Vector3D absorcoeff = Vector3D(0.013f, 0.07f, 0.145);
    Vector3D scattcoeff = Vector3D(1.09f, 1.59f, 1.79f);
    Vector3D extinction = absorcoeff + scattcoeff;
    float phase = 1 / (4 * 3.14159265359);
    Vector3D SSS = Vector3D(0.0);
    Vector3D T = Vector3D(1.0);
    Vector3D backgroundColor = light.getIntensity() * blood->getDiffuseReflectance();

    //Step 0: See the light is "behind" or in front the object
    float lightbehind = dot(wo, wj);

    if (lightbehind >= 0) {

        static std::mt19937 rng(std::random_device{}());
        static std::uniform_real_distribution<float> dist(0.5f, 3.f);

        for (int i = 0;i < 3;i++) {
            Vector3D Ls;
            float d = dist(rng);
            Ls.x = backgroundColor.x * phase * exp(-extinction.x * d);
            Ls.y = backgroundColor.y * phase * exp(-extinction.y * d);
            Ls.z = backgroundColor.z * phase * exp(-extinction.z * d);
            T.x = exp(-extinction.x * d);
            T.y = exp(-extinction.y * d);
            T.z = exp(-extinction.z * d);
            SSS += T * scattcoeff * Ls * d;
        }
        return SSS;
    }

    // Step 1: shoot a ray inside the sphere direction to light point
    Ray insideRay(point, -wo);


    //Step2: Find the point where it goes out the sphere
    Intersection itsBack;
    if (!Utils::getClosestIntersection(insideRay, objList, itsBack)) {
        return Vector3D(0.0);
    }
    Vector3D exitPoint = itsBack.itsPoint;

    // Step 3: distance inside the material
    double distanceinside = (exitPoint - point).length();

    //Step 5: Step lenght
    double steplenght = distanceinside / 32.0f;

    //Step 6: Ray-marching
    float tCurrent = 0.0;

    while (tCurrent < distanceinside) {
        Vector3D pointinside = point + (tCurrent * -wo);
        Vector3D vectortolight = (y - pointinside).normalized();
        Ray raytolight(pointinside, vectortolight, 0, Epsilon, vectortolight.length() - Epsilon);

        Intersection its2;
        Utils::getClosestIntersection(raytolight, objList, its2);
        Vector3D lastpoint = its2.itsPoint;

        float distance2 = (lastpoint - pointinside).length();
        
        Vector3D Ls;
        Ls.x = light.getIntensity().x * phase * exp(-extinction.x * distance2);
        Ls.y = light.getIntensity().y * phase * exp(-extinction.y * distance2);
        Ls.z = light.getIntensity().z * phase * exp(-extinction.z * distance2);
        SSS += T * scattcoeff * Ls * steplenght;
        T.x = T.x * exp(-extinction.x * steplenght);
        T.y = T.y * exp(-extinction.y * steplenght);
        T.z = T.z * exp(-extinction.z * steplenght);

        tCurrent += steplenght;
    }

    //Step 7: Calculate final color
    SSS += backgroundColor * T;

    return SSS;
}

