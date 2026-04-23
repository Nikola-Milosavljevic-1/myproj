#include "myFace.h"
#include "myvector3d.h"
#include "myHalfedge.h"
#include "myVertex.h"
#include <GL/glew.h>

myFace::myFace(void)
{
	adjacent_halfedge = NULL;
	normal = new myVector3D(1.0, 1.0, 1.0);
}

myFace::~myFace(void)
{
	if (normal) delete normal;
}

void myFace::computeNormal()
{
    normal->dX = 0;
    normal->dY = 0;
    normal->dZ = 0;

    myHalfedge* he = adjacent_halfedge;
    do {
        myPoint3D* curr = he->source->point;
        myPoint3D* next = he->next->source->point;

        normal->dX += (curr->Y - next->Y) * (curr->Z + next->Z);
        normal->dY += (curr->Z - next->Z) * (curr->X + next->X);
        normal->dZ += (curr->X - next->X) * (curr->Y + next->Y);

        he = he->next;
    } while (he != adjacent_halfedge);

    normal->normalize();
}
