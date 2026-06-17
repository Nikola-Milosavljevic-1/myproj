#include "myMesh.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <utility>
#include <GL/glew.h>
#include "myVector3D.h"
#include <set>

using namespace std;

myMesh::myMesh(void)
{
	/**** TODO ****/	
}


myMesh::~myMesh(void)
{
	/**** TODO ****/
	clear();
}

void myMesh::clear()
{
	for (unsigned int i = 0; i < vertices.size(); i++) if (vertices[i]) delete vertices[i];
	for (unsigned int i = 0; i < halfedges.size(); i++) if (halfedges[i]) delete halfedges[i];
	for (unsigned int i = 0; i < faces.size(); i++) if (faces[i]) delete faces[i];

	vector<myVertex*> empty_vertices;    vertices.swap(empty_vertices);
	vector<myHalfedge*> empty_halfedges; halfedges.swap(empty_halfedges);
	vector<myFace*> empty_faces;         faces.swap(empty_faces);
}

void myMesh::checkMesh()
{
	int errors = 0;

	for (auto he : halfedges)
	{
		if (he->twin != nullptr)
		{
			if (he->twin->twin != he) { cout << "Error: twin->twin != he\n"; errors++; }
			if (he->twin->source != he->next->source) { cout << "Error: twin source mismatch\n"; errors++; }
		}
	}

	for (auto he : halfedges)
	{
		if (he->next->prev != he) { cout << "Error: next->prev != he\n"; errors++; }
		if (he->prev->next != he) { cout << "Error: prev->next != he\n"; errors++; }
	}

	for (auto f : faces)
	{
		myHalfedge* he = f->adjacent_halfedge;
		do {
			if (he->adjacent_face != f) { cout << "Error: face mismatch\n"; errors++; }
			he = he->next;
		} while (he != f->adjacent_halfedge);
	}

	for (auto v : vertices)
	{
		if (v->originof != nullptr && v->originof->source != v)
		{
			cout << "Error: vertex originof mismatch\n";
			errors++;
		}
	}

	if (errors == 0) cout << "Mesh structure is valid!\n";
	else cout << errors << " errors found in mesh structure\n";
}


bool myMesh::readFile(std::string filename)
{
	string s, t, u;
	vector<int> faceids;
	myHalfedge** hedges;

	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "Unable to open file!\n";
		return false;
	}
	name = filename;

	map<pair<int, int>, myHalfedge*> twin_map;
	map<pair<int, int>, myHalfedge*>::iterator it;

	while (getline(fin, s))
	{
		stringstream myline(s);
		t = "";
		myline >> t;
		if (t == "g") {}
		else if (t == "v")
		{
			float x, y, z;
			myline >> x >> y >> z;
			myPoint3D* p = new myPoint3D(x, y, z);
			myVertex* v = new myVertex();
			v->point = p;
			vertices.push_back(v);
		}
		else if (t == "mtllib") {}
		else if (t == "usemtl") {}
		else if (t == "s") {}
		else if (t == "f")
		{
			myFace* f = new myFace();
			faceids.clear();
			while (myline >> u) {
				int v_idx = atoi((u.substr(0, u.find("/"))).c_str());
				faceids.push_back(v_idx - 1);
			}
			hedges = new myHalfedge * [faceids.size()];
			for (unsigned int i = 0; i < faceids.size(); i++) {
				int v_start = faceids[i];
				int v_end = faceids[(i + 1) % faceids.size()];

				myHalfedge* e = new myHalfedge();
				hedges[i] = e;
				e->source = vertices[faceids[i]];
				vertices[faceids[i]]->originof = e;
				e->adjacent_face = f;
				halfedges.push_back(e);

				it = twin_map.find(make_pair(v_end, v_start));
				if (it != twin_map.end()) {
					myHalfedge* twin_e = it->second;
					e->twin = twin_e;
					twin_e->twin = e;
				}
				else {
					pair<int, int> my_key(v_start, v_end);
					twin_map[my_key] = e;
				} //used AI on this part to know how to use map to find twin edge, and it works!
			}
			for (unsigned int i = 0; i < faceids.size(); i++) {
				hedges[i]->next = hedges[(i + 1) % faceids.size()];
				hedges[(i + 1) % faceids.size()]->prev = hedges[i];
			}
			f->adjacent_halfedge = hedges[0];//Reminder:do not use faceid[0] to access vertex
			faces.push_back(f);
			delete[] hedges;
		}
	}

	checkMesh();
	normalize();

	return true;
}


void myMesh::computeNormals()
{
	for (unsigned int i = 0; i < faces.size(); ++i) {
		myFace* f = faces[i];
		if (f && f->adjacent_halfedge) f->computeNormal();
	}

	for (unsigned int i = 0; i < vertices.size(); ++i) {
		myVertex* v = vertices[i];
		if (v && v->originof) v->computeNormal();
	}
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


void myMesh::splitFaceTRIS(myFace* f, myPoint3D* p)
{
	/**** TODO ****/
}

void myMesh::splitEdge(myHalfedge* e1, myPoint3D* p)
{

	/**** TODO ****/
}

void myMesh::splitFaceQUADS(myFace* f, myPoint3D* p)
{
	/**** TODO ****/
}


void myMesh::subdivisionCatmullClark()
{
	/**** TODO ****/
}

void myMesh::simplify()
{
	/**** TODO ****/
}

void myMesh::simplify(myVertex*)
{
	/**** TODO ****/
}


void myMesh::triangulate()
{
	vector<myFace*> faces_copy = faces;
	for (unsigned int i = 0; i < faces_copy.size(); i++)
		triangulate(faces_copy[i]);
}


void myMesh::createSurfaceOfRevolution(vector<myPoint3D*> profile, int nSegments)
{
	clear(); // vide le mesh existant

	int nProfile = profile.size();

	// créer tous les vertices : nSegments rotations × nProfile points
	for (int seg = 0; seg < nSegments; seg++)
	{
		double angle = 2.0 * 3.14159265 * seg / nSegments;
		double cosA = cos(angle);
		double sinA = sin(angle);

		for (int p = 0; p < nProfile; p++)
		{
			double x = profile[p]->X * cosA;
			double y = profile[p]->Y;
			double z = profile[p]->X * sinA;

			myVertex* v = new myVertex();
			v->point = new myPoint3D(x, y, z);
			vertices.push_back(v);
		}
	}

	// créer les faces (quads) entre chaque colonne
	map<pair<int, int>, myHalfedge*> twin_map;

	for (int seg = 0; seg < nSegments; seg++)
	{
		int seg_next = (seg + 1) % nSegments;

		for (int p = 0; p < nProfile - 1; p++)
		{
			// 4 sommets du quad
			int v0 = seg * nProfile + p;
			int v1 = seg_next * nProfile + p;
			int v2 = seg_next * nProfile + (p + 1);
			int v3 = seg * nProfile + (p + 1);

			int ids[4] = { v0, v1, v2, v3 };

			myFace* f = new myFace();
			faces.push_back(f);

			myHalfedge* hes[4];
			for (int i = 0; i < 4; i++)
			{
				hes[i] = new myHalfedge();
				hes[i]->source = vertices[ids[i]];
				hes[i]->adjacent_face = f;
				vertices[ids[i]]->originof = hes[i];
				halfedges.push_back(hes[i]);
			}

			for (int i = 0; i < 4; i++)
			{
				hes[i]->next = hes[(i + 1) % 4];
				hes[i]->prev = hes[(i - 1 + 4) % 4];

				int a = ids[i], b = ids[(i + 1) % 4];
				twin_map[make_pair(a, b)] = hes[i];

				auto it = twin_map.find(make_pair(b, a));
				if (it != twin_map.end())
				{
					hes[i]->twin = it->second;
					it->second->twin = hes[i];
				}
			}

			f->adjacent_halfedge = hes[0];
		}
	}
}


bool ifPointContainTriangle(myPoint3D* p1, myPoint3D* p2, myPoint3D* p3, myPoint3D* p) {
	if (!p1 || !p2 || !p3 || !p) return false;

	// Build edge vectors and point vectors
	myVector3D vAB = (*p2) - (*p1);
	myVector3D vAP = (*p) - (*p1);

	myVector3D vBC = (*p3) - (*p2);
	myVector3D vBP = (*p) - (*p2);

	myVector3D vCA = (*p1) - (*p3);
	myVector3D vCP = (*p) - (*p3);

	// Cross products for each edge with the vector to point
	myVector3D c1 = vAB.crossproduct(vAP);
	myVector3D c2 = vBC.crossproduct(vBP);
	myVector3D c3 = vCA.crossproduct(vCP);


	// Check that all cross products point to the same general direction:
	// dot products between them should be non-negative.
	double d12 = c1 * c2;
	double d13 = c1 * c3;
	double d23 = c2 * c3;

	return (d12 >= 0) && (d13 >= 0) && (d23 >= 0);
}

bool ifContainTriangle(myPoint3D* p1, myPoint3D* p2, myPoint3D* p3, const std::set<myVertex*>& vertices) {
	for (const myVertex* v : vertices) {
		if (!v || !v->point) continue;
		// skip the triangle's own vertices
		if (v->point == p1 || v->point == p2 || v->point == p3) continue;

		if (ifPointContainTriangle(p1, p2, p3, v->point)) {
			return true;
		}
	}
	return false;
}

bool ifPointsConvex(myPoint3D* p1, myPoint3D* p2, myPoint3D* p3, myVector3D* normal) {

	myVector3D v12 = (*p2) - (*p1);
	myVector3D v23 = (*p3) - (*p2);

	myVector3D cross = v12.crossproduct(v23);
	double product = cross * *normal;
	return product > 0;
}


//return false if already triangle, true othewise.
bool myMesh::triangulate(myFace* f)
{
	vector<myHalfedge*> hes;
	myHalfedge* he = f->adjacent_halfedge;
	do {
		hes.push_back(he);
		he = he->next;
	} while (he != f->adjacent_halfedge);

	if (hes.size() == 3) return false;

	myVertex* v0 = hes[0]->source;
	vector<myHalfedge*> diags;

	for (unsigned int i = 1; i < hes.size() - 1; i++)
	{
		myFace* newface = new myFace();
		faces.push_back(newface);

		myHalfedge* h0 = new myHalfedge();
		myHalfedge* h1 = hes[i];
		myHalfedge* h2 = new myHalfedge();

		h0->source = v0;
		h2->source = hes[i + 1]->source;

		h0->adjacent_face = newface;
		h1->adjacent_face = newface;
		h2->adjacent_face = newface;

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
		else if (i == hes.size() - 2)
		{
			hes[hes.size() - 1]->adjacent_face = newface;
			h0->next = h1; h1->prev = h0;
			h1->next = hes[hes.size() - 1]; hes[hes.size() - 1]->prev = h1;
			hes[hes.size() - 1]->next = h0; h0->prev = hes[hes.size() - 1];
			newface->adjacent_halfedge = h0;
			h0->twin = nullptr;
			diags.push_back(h0);
			halfedges.push_back(h0);
		}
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

		v0->originof = hes[0];
		hes[i]->source->originof = h1;
		hes[i + 1]->source->originof = h2;
	}

	for (unsigned int i = 0; i < diags.size() - 1; i += 2)
	{
		diags[i]->twin = diags[i + 1];
		diags[i + 1]->twin = diags[i];
	}

	faces.erase(std::remove(faces.begin(), faces.end(), f), faces.end());
	delete f;

	return true;
}