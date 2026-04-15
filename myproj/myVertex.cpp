#include "myVertex.h"
#include "myvector3d.h"
#include "myHalfedge.h"
#include "myFace.h"

myVertex::myVertex(void)
{
	point = NULL;
	originof = NULL;
	normal = new myVector3D(1.0,1.0,1.0);
}

myVertex::~myVertex(void)
{
	if (normal) delete normal;
}

void myVertex::computeNormal()
{
    myHalfedge* step = originof;
    normal->dX = normal->dY = normal->dZ = 0;
    int counter = 0;
    do {
        if (step->adjacent_face != nullptr && step->adjacent_face->normal != nullptr)
        {
            myVector3D* fn = step->adjacent_face->normal;
            *normal += *fn;
            counter++;
        }
        if (step->twin == nullptr) break;
        step = step->twin->next;
    } while (step != originof);

    if (counter > 0)
    {
        normal->dX /= counter;
        normal->dY /= counter;
        normal->dZ /= counter;
    }
}
