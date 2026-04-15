#include "myMesh.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <utility>
#include <GL/glew.h>
#include "myvector3d.h"

using namespace std;

myMesh::myMesh(void)
{
	/**** TODO ****/
}


myMesh::~myMesh(void)
{
	/**** TODO ****/
}

void myMesh::clear()
{
	for (unsigned int i = 0; i < vertices.size(); i++) if (vertices[i]) delete vertices[i];
	for (unsigned int i = 0; i < halfedges.size(); i++) if (halfedges[i]) delete halfedges[i];
	for (unsigned int i = 0; i < faces.size(); i++) if (faces[i]) delete faces[i];

	vector<myVertex *> empty_vertices;    vertices.swap(empty_vertices);
	vector<myHalfedge *> empty_halfedges; halfedges.swap(empty_halfedges);
	vector<myFace *> empty_faces;         faces.swap(empty_faces);
}

void myMesh::checkMesh()
{
	vector<myHalfedge *>::iterator it;
	for (it = halfedges.begin(); it != halfedges.end(); it++)
	{
		if ((*it)->twin == NULL)
			break;
	}
	if (it != halfedges.end())
		cout << "Error! Not all edges have their twins!\n";
	else cout << "Each edge has a twin!\n";
}


bool myMesh::readFile(std::string filename)
{
	string s, t, u;
	vector<int> faceids;
	myHalfedge **hedges;

	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "Unable to open file!\n";
		return false;
	}
	name = filename;

	map<pair<int, int>, myHalfedge *> twin_map;
	map<pair<int, int>, myHalfedge *>::iterator it;

	while (getline(fin, s))
	{
		stringstream myline(s);
		myline >> t;
		if (t == "g") {}
		else if (t == "v")
		{
			float x, y, z;
			myline >> x >> y >> z;
			cout << "v " << x << " " << y << " " << z << endl;
			myPoint3D* p = new myPoint3D(x, y, z);
			myVertex* v = new myVertex;
			v->point = p;
			vertices.push_back(v);
		}
		else if (t == "mtllib") {}
		else if (t == "usemtl") {}
		else if (t == "s") {}
		else if (t == "f")
		{

			faceids.clear();
			while (myline >> u) // read indices of vertices from a face into a container - it helps to access them later 
				faceids.push_back(atoi((u.substr(0, u.find("/"))).c_str()) - 1);
			if (faceids.size() < 3) // ignore degenerate faces
				continue;

			hedges = new myHalfedge * [faceids.size()]; // allocate the array for storing pointers to half-edges
			for (unsigned int i = 0; i < faceids.size(); i++)
				hedges[i] = new myHalfedge(); // pre-allocate new half-edges

			myFace* f = new myFace(); // allocate the new face
			f->adjacent_halfedge = hedges[0]; // connect the face with incident edge


			while (myline >> u) cout << " " << atoi((u.substr(0, u.find("/"))).c_str());

			cout << endl;

			for (unsigned int i = 0; i < faceids.size(); i++)
			{
				int iplusone = (i + 1) % faceids.size();
				int iminusone = (i - 1 + faceids.size()) % faceids.size();

				// connect prev and next
				hedges[i]->next = hedges[iplusone];
				hedges[i]->prev = hedges[iminusone];

				// set origin vertex
				hedges[i]->source = vertices[faceids[i]];
				vertices[faceids[i]]->originof = hedges[i];

				// set face
				hedges[i]->adjacent_face = f;

				// search for the twin using twin_map
				int a = faceids[i];
				int b = faceids[iplusone];

				pair<int, int> key = make_pair(a, b);
				pair<int, int> twin_key = make_pair(b, a);
		
				twin_map[key] = hedges[i];

				it = twin_map.find(twin_key);
				if (it != twin_map.end())
				{
					hedges[i]->twin = it->second;
					it->second->twin = hedges[i];
				}
				else
					hedges[i]->twin = nullptr;

				// push edge to halfedges
				halfedges.push_back(hedges[i]);
			}

			// push face
			faces.push_back(f);
			delete[] hedges;
			// push faces to faces in myMesh
			
		}
	}

	checkMesh();
	normalize();

	return true;
}

void myMesh::normalize()
{
	if (vertices.size() < 1) return;

	int tmpxmin = 0, tmpymin = 0, tmpzmin = 0, tmpxmax = 0, tmpymax = 0, tmpzmax = 0;

	for (unsigned int i = 0; i < vertices.size(); i++) {
		if (vertices[i]->point->X < vertices[tmpxmin]->point->X) tmpxmin = i;
		if (vertices[i]->point->X > vertices[tmpxmax]->point->X) tmpxmax = i;

		if (vertices[i]->point->Y < vertices[tmpymin]->point->Y) tmpymin = i;
		if (vertices[i]->point->Y > vertices[tmpymax]->point->Y) tmpymax = i;

		if (vertices[i]->point->Z < vertices[tmpzmin]->point->Z) tmpzmin = i;
		if (vertices[i]->point->Z > vertices[tmpzmax]->point->Z) tmpzmax = i;
	}

	double xmin = vertices[tmpxmin]->point->X, xmax = vertices[tmpxmax]->point->X,
		ymin = vertices[tmpymin]->point->Y, ymax = vertices[tmpymax]->point->Y,
		zmin = vertices[tmpzmin]->point->Z, zmax = vertices[tmpzmax]->point->Z;

	double scale = (xmax - xmin) > (ymax - ymin) ? (xmax - xmin) : (ymax - ymin);
	scale = scale > (zmax - zmin) ? scale : (zmax - zmin);

	for (unsigned int i = 0; i < vertices.size(); i++) {
		vertices[i]->point->X -= (xmax + xmin) / 2;
		vertices[i]->point->Y -= (ymax + ymin) / 2;
		vertices[i]->point->Z -= (zmax + zmin) / 2;

		vertices[i]->point->X /= scale;
		vertices[i]->point->Y /= scale;
		vertices[i]->point->Z /= scale;
	}
}


void myMesh::splitFaceTRIS(myFace *f, myPoint3D *p)
{
	/**** TODO ****/
}

void myMesh::splitEdge(myHalfedge *e1, myPoint3D *p)
{

	/**** TODO ****/
}

void myMesh::splitFaceQUADS(myFace *f, myPoint3D *p)
{
	/**** TODO ****/
}


void myMesh::subdivisionCatmullClark()
{
	/**** TODO ****/
}


void myMesh::computeNormals()
{
	for (unsigned int i = 0; i < faces.size(); i++)
		faces[i]->computeNormal();

	for (unsigned int i = 0; i < vertices.size(); i++)
		if (vertices[i]->originof != nullptr)
			vertices[i]->computeNormal();
}

void myMesh::triangulate()
{
	vector<myFace*> faces_copy = faces;
	for (unsigned int i = 0; i < faces_copy.size(); i++)
		triangulate(faces_copy[i]);
}

bool myMesh::triangulate(myFace* f)
{
	// collecter tous les half-edges de la face
	vector<myHalfedge*> hes;
	myHalfedge* he = f->adjacent_halfedge;
	do {
		hes.push_back(he);
		he = he->next;
	} while (he != f->adjacent_halfedge);

	// si déjà triangle, rien à faire
	if (hes.size() == 3) return false;

	myVertex* v0 = hes[0]->source;

	vector<myHalfedge*> diags; // stocker les diagonales pour lier les twins

	for (unsigned int i = 1; i < hes.size() - 1; i++)
	{
		myFace* newface = new myFace();
		faces.push_back(newface);

		myHalfedge* h0 = new myHalfedge(); // v0 -> vi
		myHalfedge* h1 = hes[i];           // vi -> vi+1 (existant)
		myHalfedge* h2 = new myHalfedge(); // vi+1 -> v0

		h0->source = v0;
		h2->source = hes[i + 1]->source;

		h0->adjacent_face = newface;
		h1->adjacent_face = newface;
		h2->adjacent_face = newface;

		// premier triangle : utiliser hes[0] à la place de h0
		if (i == 1)
		{
			hes[0]->adjacent_face = newface;
			hes[0]->next = h1; h1->prev = hes[0];
			h1->next = h2;     h2->prev = h1;
			h2->next = hes[0]; hes[0]->prev = h2;
			newface->adjacent_halfedge = hes[0];
			h2->twin = nullptr;
			diags.push_back(h2);
			halfedges.push_back(h2);
		}
		// dernier triangle : utiliser hes[last] à la place de h2
		else if (i == hes.size() - 2)
		{
			hes[hes.size() - 1]->adjacent_face = newface;
			h0->next = h1;              h1->prev = h0;
			h1->next = hes[hes.size() - 1]; hes[hes.size() - 1]->prev = h1;
			hes[hes.size() - 1]->next = h0; h0->prev = hes[hes.size() - 1];
			newface->adjacent_halfedge = h0;
			h0->twin = nullptr;
			diags.push_back(h0);
			halfedges.push_back(h0);
		}
		// triangles du milieu
		else
		{
			h0->next = h1; h1->next = h2; h2->next = h0;
			h0->prev = h2; h1->prev = h0; h2->prev = h1;
			newface->adjacent_halfedge = h0;
			h0->twin = nullptr;
			h2->twin = nullptr;
			diags.push_back(h0);
			diags.push_back(h2);
			halfedges.push_back(h0);
			halfedges.push_back(h2);
		}

		// mettre a jour originof
		v0->originof = hes[0];
		hes[i]->source->originof = h1;
		hes[i + 1]->source->originof = h2;
	}

	// lier les twins des diagonales internes
	for (unsigned int i = 0; i < diags.size() - 1; i += 2)
	{
		diags[i]->twin = diags[i + 1];
		diags[i + 1]->twin = diags[i];
	}

	// supprimer l'ancienne face
	faces.erase(std::remove(faces.begin(), faces.end(), f), faces.end());
	delete f;

	return true;
}