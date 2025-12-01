#include <iostream>
#include <algorithm>

#include "core/film.h"
#include "core/matrix4x4.h"
#include "core/ray.h"
#include "core/utils.h"
#include "core/scene.h"


#include "shapes/sphere.h"
#include "shapes/infiniteplan.h"

#include "cameras/ortographic.h"
#include "cameras/perspective.h"

#include "shaders/intersectionshader.h"
#include "shaders/depthshader.h"
#include "shaders/normalshader.h"
#include "shaders/whitted.h"
#include "shaders/hemispherical.h"
#include "shaders/hemisphericalarea.h"
#include "shaders/purepath.h"
#include "shaders/nexteventestimation.h"

#include "materials/phong.h"
#include "materials/emissive.h"
#include "materials/mirror.h"
#include "materials/transmissive.h"
#include "materials/SubsurfaceScattering.h"

#include <chrono>

using namespace std::chrono;

typedef std::chrono::duration<double, std::milli> durationMs;


void buildSceneCornellBox(Camera*& cam, Film*& film,
    Scene myScene)
{
    /* **************************** */
/* Declare and place the camera */
/* **************************** */
    Matrix4x4 cameraToWorld = Matrix4x4::translate(Vector3D(0, 0, -3));
    double fovDegrees = 60;
    double fovRadians = Utils::degreesToRadians(fovDegrees);
    cam = new PerspectiveCamera(cameraToWorld, fovRadians, *film);

    /* ********* */
    /* Materials */
    /* ********* */
    Material* redDiffuse = new Phong(Vector3D(0.7, 0.2, 0.3), Vector3D(0, 0, 0), 100);
    Material* greenDiffuse = new Phong(Vector3D(0.2, 0.7, 0.3), Vector3D(0, 0, 0), 100);
    Material* greyDiffuse = new Phong(Vector3D(0.8, 0.8, 0.8), Vector3D(0, 0, 0), 100);
    Material* skin = new SubsurfaceScattering(Vector3D(0.63, 0.44, 0.34), Vector3D(0.2, 0.2, 0.2), 80);
    Material* cyandiffuse = new Phong(Vector3D(0.2, 0.8, 0.8), Vector3D(0, 0, 0), 100);
    Material* emissive1 = new Emissive(Vector3D(25, 25, 25), Vector3D(0.5));


    Material* mirror = new Mirror();
    Material* transmissive = new Transmissive(0.7);

    /* ******* */
    /* Objects */
    /* ******* */
    double offset = 3.0;
    Matrix4x4 idTransform;
    // Construct the Cornell Box
    Shape* leftPlan = new InfinitePlan(Vector3D(-offset - 1, 0, 0), Vector3D(1, 0, 0), redDiffuse);
    Shape* rightPlan = new InfinitePlan(Vector3D(offset + 1, 0, 0), Vector3D(-1, 0, 0), greenDiffuse);
    Shape* topPlan = new InfinitePlan(Vector3D(0, offset, 0), Vector3D(0, -1, 0), greyDiffuse);
    Shape* bottomPlan = new InfinitePlan(Vector3D(0, -offset, 0), Vector3D(0, 1, 0), greyDiffuse);
    Shape* frontPlan = new InfinitePlan(Vector3D(0, 0, -2 * offset), Vector3D(0, 0, 1), greyDiffuse);
    Shape* backPlan = new InfinitePlan(Vector3D(0, 0, 3 * offset), Vector3D(0, 0, -1), greyDiffuse);
    Shape* square_emissive1 = new Square(Vector3D(-1.0, 3.0, 4.5), Vector3D(2.0, 0.0, 0.0), Vector3D(0.0, 0.0, 2.0), Vector3D(0.0, -1.0, 0.0), emissive1);
   
    


    myScene.AddObject(leftPlan);
    myScene.AddObject(frontPlan);
    myScene.AddObject(rightPlan);
    myScene.AddObject(topPlan);
    myScene.AddObject(bottomPlan);
    myScene.AddObject(backPlan);
    myScene.AddObject(square_emissive1);
   


    // Place the Spheres inside the Cornell Box
    double radius = 1;

    Matrix4x4 sphereTransform2;
    sphereTransform2 = Matrix4x4::translate(Vector3D(0.0, -offset + 4 * radius, 2.5));
    Shape* s2 = new Sphere(radius, sphereTransform2, skin);

    Matrix4x4 sphereTransform1;
    sphereTransform1 = Matrix4x4::translate(Vector3D(-1.5, -offset + 1 * radius, 6.5));
    Shape* s1 = new Sphere(radius, sphereTransform1, skin);

    Matrix4x4 sphereTransform3;
    sphereTransform3 = Matrix4x4::translate(Vector3D(1.8, -offset + 2 * radius, 5.9));
    Shape* s3 = new Sphere(radius, sphereTransform3, skin);
    

    myScene.AddObject(s2);
    myScene.AddObject(s1);
    myScene.AddObject(s3);
}


void buildSceneSphere(Camera*& cam, Film*& film,
    Scene myScene)
{
    /* **************************** */
      /* Declare and place the camera */
      /* **************************** */
      // By default, this gives an ID transform
      //  which means that the camera is located at (0, 0, 0)
      //  and looking at the "+z" direction
    Matrix4x4 cameraToWorld;
    double fovDegrees = 60;
    double fovRadians = Utils::degreesToRadians(fovDegrees);
    cam = new PerspectiveCamera(cameraToWorld, fovRadians, *film);


    /* ************************** */
    /* DEFINE YOUR MATERIALS HERE */
    /* ************************** */
    Material* green_100 = new Phong(Vector3D(0.2, 0.7, 0.3), Vector3D(0.2, 0.6, 0.2), 50);

    // Define and place a sphere
    Matrix4x4 sphereTransform1;
    sphereTransform1 = sphereTransform1.translate(Vector3D(-1.25, 0.5, 4.0));
    Shape* s1 = new Sphere(1.0, sphereTransform1, green_100);

    // Define and place a sphere
    Matrix4x4 sphereTransform2;
    sphereTransform2 = sphereTransform2.translate(Vector3D(1.25, 0.0, 9));
    Shape* s2 = new Sphere(1.25, sphereTransform2, green_100);

    // Define and place a sphere
    Matrix4x4 sphereTransform3;
    sphereTransform3 = sphereTransform3.translate(Vector3D(1.0, -0.75, 3.5));
    Shape* s3  = new Sphere(0.25, sphereTransform3, green_100);

    // Store the objects in the object list
    myScene.AddObject(s1);
    myScene.AddObject(s2);
    myScene.AddObject(s3);

}

void raytrace(Camera*& cam, Shader*& shader, Film*& film,
    std::vector<Shape*>*& objectsList, std::vector<LightSource*>*& lightSourceList)
{

    double my_PI = 0.0;
    double n_estimations = 0.0;
    unsigned int sizeBar = 40;

    size_t resX = film->getWidth();
    size_t resY = film->getHeight();

    // Main raytracing loop
    // Out-most loop invariant: we have rendered lin lines
    for (size_t lin = 0; lin < resY; lin++)
    {
        // Show progression
        double progress = (double)lin / double(resY);
        Utils::printProgress(progress);

        // Inner loop invariant: we have rendered col columns
        for (size_t col = 0; col < resX; col++)
        {
            // Compute the pixel position in NDC
            double x = (double)(col + 0.5) / resX;
            double y = (double)(lin + 0.5) / resY;
            // Generate the camera ray
            Ray cameraRay = cam->generateRay(x, y);
            Vector3D pixelColor = Vector3D(0.0);

            // Compute ray color according to the used shader
            pixelColor += shader->computeColor(cameraRay, *objectsList, *lightSourceList);

            // Store the pixel color
            film->setPixelValue(col, lin, pixelColor);
        }
    }


}


//------------TASK 1---------------------//
void PaintImage(Film* film)
{
    unsigned int sizeBar = 40;

    size_t resX = film->getWidth();
    size_t resY = film->getHeight();

    // Main Image Loop
    for (size_t lin = 0; lin < resY; lin++)
    {
        // Show progression
        if (lin % (resY / sizeBar) == 0)
            std::cout << ".";

        for (size_t col = 0; col < resX; col++)
        {
            //CHANGE...()
            Vector3D random_color = Vector3D((float)col / (float)resX, (float)lin / (float)resY, 0.0);
            film->setPixelValue(col, lin, random_color);

        }
    }
}

int main()
{
    std::string separator = "\n----------------------------------------------\n";
    std::string separatorStar = "\n**********************************************\n";
    std::cout << separator << "RT-ACG - Ray Tracer for \"Advanced Computer Graphics\"" << separator << std::endl;

    // Create an empty film
    Film* film;
    film = new Film(720, 512);


    // Declare the shader
    Vector3D bgColor(0.0, 0.0, 0.0); // Background color (for rays which do not intersect anything)
    Vector3D intersectionColor(1, 0, 0);

    //First Assignment
    Shader* shader = new IntersectionShader(intersectionColor, bgColor);
    Shader* depthshader = new DepthShader(intersectionColor, 7.5f, bgColor);
    Shader* normalshader = new NormalShader(intersectionColor, bgColor);
    Shader* whitted = new Whitted(intersectionColor, bgColor);
    Shader* hemispherical = new Hemispherical(intersectionColor, bgColor);
    Shader* hemisphericalarea = new HemisphericalArea(intersectionColor, bgColor);
    Shader* purepath = new PurePath(intersectionColor, bgColor);
    Shader* nexteventestimation = new NextEventEstimation(intersectionColor, bgColor);
    //(... normal, whitted) ...



    // Build the scene---------------------------------------------------------
    //
    // Declare pointers to all the variables which describe the scene
    Camera* cam;
    Scene myScene;
    //Create Scene Geometry and Illumiantion
    //buildSceneSphere(cam, film, myScene);                                                    //Task 2,3,4;
    buildSceneCornellBox(cam, film, myScene);                                                  //Task 5

    //---------------------------------------------------------------------------

    //Paint Image ONLY TASK 1
    //PaintImage(film);                                                                        //Task 1

    // Launch some rays! TASK 2,3,...  
    auto start = high_resolution_clock::now();
    //raytrace(cam, shader, film, myScene.objectsList, myScene.LightSourceList);               //Task 2
    //raytrace(cam, depthshader, film, myScene.objectsList, myScene.LightSourceList);          //Task 3
    //raytrace(cam, normalshader, film, myScene.objectsList, myScene.LightSourceList);         //Task 4
    //raytrace(cam, whitted, film, myScene.objectsList, myScene.LightSourceList);                //Task 5
    //raytrace(cam, hemispherical, film, myScene.objectsList, myScene.LightSourceList);
    raytrace(cam, hemisphericalarea, film, myScene.objectsList, myScene.LightSourceList);
    //raytrace(cam, purepath, film, myScene.objectsList, myScene.LightSourceList);
    //raytrace(cam, nexteventestimation, film, myScene.objectsList, myScene.LightSourceList);
    auto stop = high_resolution_clock::now();



    // Save the final result to file
    std::cout << "\n\nSaving the result to file output.bmp\n" << std::endl;
    film->save();
    film->saveEXR();

    float durationS = (durationMs(stop - start) / 1000.0).count();
    std::cout << "FINAL_TIME(s): " << durationS << std::endl;


    std::cout << "\n\n" << std::endl;
    return 0;
}