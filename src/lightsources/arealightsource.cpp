#include "arealightsource.h"

AreaLightSource::AreaLightSource(Square* areaLightsource_) :
    myAreaLightsource(areaLightsource_)
{ }



Vector3D AreaLightSource::getIntensity() const
{
    return myAreaLightsource->getMaterial().getEmissiveRadiance();
}


Vector3D AreaLightSource::sampleLightPosition()   const
{
    // Get two i.i.d. random numbers between 0–1
    double xi1 = static_cast<double>(std::rand()) / RAND_MAX;
    double xi2 = static_cast<double>(std::rand()) / RAND_MAX;

    // Compute random point on the square
    const Vector3D& corner = myAreaLightsource->corner;
    const Vector3D& v1 = myAreaLightsource->v1;
    const Vector3D& v2 = myAreaLightsource->v2;

    Vector3D randomPoint = corner + (xi1 * v1) + (xi2 * v2);

    return randomPoint;
}

