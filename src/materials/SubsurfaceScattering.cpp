#include "SubsurfaceScattering.h"
#include <numbers>   // std::numbers::pi

#include <iostream>

SubsurfaceScattering::SubsurfaceScattering() {

}

SubsurfaceScattering::SubsurfaceScattering(Vector3D Kd_, Vector3D Ks_, float alpha_) :
    rho_d(Kd_), Ks(Ks_), alpha(alpha_) {
}


Vector3D SubsurfaceScattering::getReflectance(const Vector3D& n, const Vector3D& wo,
    const Vector3D& wi) const {

    //FILL(...)
    const Vector3D& wr = ((2.0 * dot(n, wi) * n) - wi).normalized();
    const double pi = std::numbers::pi;
    const double specCos = std::max(0.0, dot(wo, wr));
    const double specularNormalization = (alpha + 2.0) / (2.0 * pi);

    Vector3D refl = rho_d / pi;
    if (specCos > 0.0) {
        refl += Ks * specularNormalization * std::pow(specCos, alpha);
    }

    return refl;

};

double SubsurfaceScattering::getIndexOfRefraction() const
{
    std::cout << "Warning! Calling \"Material::getIndexOfRefraction()\" for a non-transmissive material"
        << std::endl;

    return -1;
}


Vector3D SubsurfaceScattering::getEmissiveRadiance() const
{
    return Vector3D(0.0);
}


Vector3D SubsurfaceScattering::getDiffuseReflectance() const
{
    return rho_d;
}

