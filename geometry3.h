/**** Basic setup for defining and drawing objects ****/
// Moved to a header for the second OpenGL program

#ifndef __INCLUDEGEOMETRY
#define __INCLUDEGEOMETRY

#include <vector>
#include <cstdio>
#include <cstdlib>

#include <limits>       // std::numeric_limits

const int numobjects = 2; // ** NEW ** number of objects for buffer 
const int numperobj = 3;
const int ncolors = 4;

GLuint VAOs[numobjects + ncolors], teapotVAO; // A VAO for each object
GLuint buffers[numperobj*numobjects + ncolors + 1], teapotbuffers[3]; // ** NEW ** List of buffers for geometric data 
GLuint objects[numobjects]; // ** NEW ** For each object
GLenum PrimType[numobjects];
GLsizei NumElems[numobjects];

// For the geometry of the teapot
std::vector <glm::vec3> teapotVertices;
std::vector <glm::vec3> teapotNormals;
std::vector <unsigned int> teapotIndices;

// To be used as a matrix stack for the modelview.
std::vector <glm::mat4> modelviewStack;

// ** NEW ** Floor Geometry is specified with a vertex array
// ** NEW ** Same for other Geometry 

enum { Vertices, Colors, Elements }; // For arrays for object 
enum { FLOOR, CUBE }; // For objects, for the floor

const GLfloat floorverts[4][3] = 
{
	{  0.5,  0.5, 0.0 },
	{ -0.5,  0.5, 0.0 },
	{ -0.5, -0.5, 0.0 },
	{  0.5, -0.5, 0.0 }
};

const GLfloat floorcol[4][3] = 
{
	{ 1.0, 1.0, 1.0 },
	{ 1.0, 1.0, 1.0 },
	{ 1.0, 1.0, 1.0 },
	{ 1.0, 1.0, 1.0 }
};

const GLubyte floorinds[1][6] = 
{ { 0, 1, 2, 0, 2, 3 } };

const GLfloat floortex[4][2] = 
{
	{ 1.0, 1.0 },
	{ 0.0, 1.0 },
	{ 0.0, 0.0 },
	{ 1.0, 0.0 }
};

// CUBES FOR ADDING TO THE SCENE
const GLfloat wd = 0.1;
const GLfloat ht = 0.5;

const GLfloat _cubecol[4][3] = 
{
	{ 1.0, 0.0, 0.0 },
	{ 0.0, 1.0, 0.0 },
	{ 0.0, 0.0, 1.0 },
	{ 1.0, 1.0, 0.0 } 
};

const GLfloat cubeverts_old[8][3] = 
{
	{ -wd, -wd, 0.0 },{ -wd, wd, 0.0 },{ wd, wd, 0.0 },{ wd, -wd, 0.0 },
	{ -wd, -wd, ht },{ wd, -wd, ht },{ wd, wd, ht },{ -wd, wd, ht }
};

GLfloat cubecol[12][3];

const GLubyte cubeinds_old[12][3] = {
	{ 0, 1, 2 },{ 0, 2, 3 }, // BOTTOM 
	{ 4, 5, 6 },{ 4, 6, 7 }, // TOP 
	{ 0, 4, 7 },{ 0, 7, 1 }, // LEFT 
	{ 0, 3, 5 },{ 0, 5, 4 }, // FRONT
	{ 3, 2, 6 },{ 3, 6, 5 }, // RIGHT 
	{ 1, 7, 6 },{ 1, 6, 2 } // BACK
};

// Cube dimensions matching original: wd=0.1, ht=0.5, Z is up
// 24 vertices (4 per face × 6 faces): x, y, z,  nx, ny, nz,  u, v
static const GLfloat cubeverts[] = {
    // Bottom face (z=0.0, normal 0,0,-1)
    -wd, -wd, 0.0f,   0, 0,-1,   0, 0,
     wd, -wd, 0.0f,   0, 0,-1,   1, 0,
     wd,  wd, 0.0f,   0, 0,-1,   1, 1,
    -wd,  wd, 0.0f,   0, 0,-1,   0, 1,
    // Top face    (z=ht,  normal 0,0,+1)
    -wd, -wd,   ht,   0, 0, 1,   0, 0,
     wd, -wd,   ht,   0, 0, 1,   1, 0,
     wd,  wd,   ht,   0, 0, 1,   1, 1,
    -wd,  wd,   ht,   0, 0, 1,   0, 1,
    // Front face  (y=-wd, normal 0,-1,0)
    -wd, -wd, 0.0f,   0,-1, 0,   0, 0,
     wd, -wd, 0.0f,   0,-1, 0,   1, 0,
     wd, -wd,   ht,   0,-1, 0,   1, 1,
    -wd, -wd,   ht,   0,-1, 0,   0, 1,
    // Back face   (y=+wd, normal 0,+1,0)
     wd,  wd, 0.0f,   0, 1, 0,   0, 0,
    -wd,  wd, 0.0f,   0, 1, 0,   1, 0,
    -wd,  wd,   ht,   0, 1, 0,   1, 1,
     wd,  wd,   ht,   0, 1, 0,   0, 1,
    // Left face   (x=-wd, normal -1,0,0)
    -wd,  wd, 0.0f,  -1, 0, 0,   0, 0,
    -wd, -wd, 0.0f,  -1, 0, 0,   1, 0,
    -wd, -wd,   ht,  -1, 0, 0,   1, 1,
    -wd,  wd,   ht,  -1, 0, 0,   0, 1,
    // Right face  (x=+wd, normal +1,0,0)
     wd, -wd, 0.0f,   1, 0, 0,   0, 0,
     wd,  wd, 0.0f,   1, 0, 0,   1, 0,
     wd,  wd,   ht,   1, 0, 0,   1, 1,
     wd, -wd,   ht,   1, 0, 0,   0, 1,
};

static const GLubyte cubeinds[] = {
     0, 1, 2,   0, 2, 3,   // bottom
     4, 5, 6,   4, 6, 7,   // top
     8, 9,10,   8,10,11,   // front
    12,13,14,  12,14,15,   // back
    16,17,18,  16,17,19,   // left  
    20,21,22,  20,22,23,   // right
};


void initobject(GLuint object, GLfloat * vert, GLint sizevert, GLfloat * col, GLint sizecol, GLubyte * inds, GLint sizeind, GLenum type);
void drawobject(GLuint object);
void initcubes(GLuint object, GLfloat * vert, GLint sizevert, GLubyte * inds, GLint sizeind, GLenum type);
void drawcolor(GLuint object, GLuint color);
void inittexture(const char * filename, GLuint program);
void drawtexture(GLuint object, GLuint texture);
void loadteapot(std::string& path_to_teapot_obj);
void drawteapot();
void pushMatrix(glm::mat4);
void popMatrix(glm::mat4&);

// This function takes in a vertex, color, index and type array 
// And does the initialization for an object.  
// The partner function below it draws the object 

void initobject(GLuint object, GLfloat * vert, GLint sizevert, GLfloat * col, GLint sizecol, GLubyte * inds, GLint sizeind, GLenum type) 
{
	int offset = object * numperobj;
	glBindVertexArray(VAOs[object]);
	glBindBuffer(GL_ARRAY_BUFFER, buffers[Vertices + offset]);
	glBufferData(GL_ARRAY_BUFFER, sizevert, vert, GL_STATIC_DRAW);
	
	// Use layout location 0 for the vertices
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

	glBindBuffer(GL_ARRAY_BUFFER, buffers[Colors + offset]);
	glBufferData(GL_ARRAY_BUFFER, sizecol, col, GL_STATIC_DRAW);
	
	// Use layout location 1 for the colors
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[Elements + offset]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeind, inds, GL_STATIC_DRAW);
	PrimType[object] = type;
	NumElems[object] = sizeind;
	
	// Prevent further modification of this VAO by unbinding it
	glBindVertexArray(0);
}

// Very basic code to read a ppm file
// And then set up buffers for texture coordinates
void inittexture(const char * filename, GLuint program) 
{
	int i, j, k;
	FILE * fp = nullptr;
	
	//FILE* 
	fp = std::fopen(filename, "rb");
    if (!fp)
    {
        std::cout<<"\nError texture file - File opening failed : " << filename << "\n";
        //return is_ok;
		exit(-1);
    }
	
	fscanf(fp, "%*s %*d %*d %*d%*c");
	for (i = 0; i < 256; i++)
	{
		for (j = 0; j < 256; j++)
		{
			for (k = 0; k < 3; k++)
			{
				fscanf(fp, "%c", &(woodtexture[i][j][k]));
			}
		}
	}
	fclose(fp);

	// Set up Texture Coordinates
	glGenTextures(1, texNames);
	glBindVertexArray(VAOs[FLOOR]);
	glBindBuffer(GL_ARRAY_BUFFER, buffers[numobjects*numperobj + ncolors]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(floortex), floortex, GL_STATIC_DRAW);
	
	// Use layout location 2 for texcoords
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), 0);

	glActiveTexture(GL_TEXTURE0);
	glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, texNames[0]);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256, 256, 0, GL_RGB, GL_UNSIGNED_BYTE,
		woodtexture);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glBindVertexArray(0);
	
	// Define a sampler.  See page 709 in red book, 7th ed.
	GLint texsampler;
	texsampler = glGetUniformLocation(program, "tex");
	
	// Note that the value assigned to the texture sampler is n, where n is the active
	// texture number provided to glActiveTexture(). In this case, it's texture unit 0.
	glUniform1i(texsampler, 0);
	istex = glGetUniformLocation(program, "istex");
}

// This function initializes a bunch of color cubes
void initcubes_old(GLuint object, GLfloat * vert, GLint sizevert, GLubyte * inds, GLint sizeind, GLenum type) 
{
	for (int i = 0; i < ncolors; i++) 
	{
		for (int j = 0; j < 8; j++)
		{
			for (int k = 0; k < 3; k++)
			{
				cubecol[j][k] = _cubecol[i][k];
			}
		}
			
		glBindVertexArray(VAOs[object + i]);
		int offset = object * numperobj;
		int base = numobjects * numperobj;
		glBindBuffer(GL_ARRAY_BUFFER, buffers[Vertices + offset]);
		glBufferData(GL_ARRAY_BUFFER, sizevert, vert, GL_STATIC_DRAW);
		
		// Use layout location 0 for the vertices
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

		glBindBuffer(GL_ARRAY_BUFFER, buffers[base + i]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(cubecol), cubecol, GL_STATIC_DRAW);
		
		// Use layout location 1 for the colors
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[Elements + offset]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeind, inds, GL_STATIC_DRAW);
		PrimType[object] = type;
		NumElems[object] = sizeind;
		
		// Prevent further modification of this VAO by unbinding it
		glBindVertexArray(0);
	}
}

// And a function to draw with them, similar to drawobject but with color
void drawcolor_old(GLuint object, GLuint color) 
{
	glBindVertexArray(VAOs[object + color]);
	glDrawElements(PrimType[object], NumElems[object], GL_UNSIGNED_BYTE, 0);
	glBindVertexArray(0);
}

void initcubes(GLuint object, GLfloat* vert, GLint sizevert, GLubyte* inds, GLint sizeind, GLenum type)
{
    // Each vertex now has: position(3) + normal(3) + texcoord(2) = 8 floats interleaved
    GLsizei stride = 8 * sizeof(GLfloat);

    for (int i = 0; i < ncolors; i++)
    {
        glBindVertexArray(VAOs[object + i]);

        int offset = object * numperobj;

        // --- Single interleaved vertex buffer (pos + normal + uv) ---
        glBindBuffer(GL_ARRAY_BUFFER, buffers[Vertices + offset]);
        glBufferData(GL_ARRAY_BUFFER, sizevert, vert, GL_STATIC_DRAW);

        // location = 0 : position (x, y, z)
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

        // location = 1 : normal (nx, ny, nz)
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                              (void*)(3 * sizeof(GLfloat)));

        // location = 2 : texcoord (u, v)
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride,
                              (void*)(6 * sizeof(GLfloat)));

        // --- Index buffer ---
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers[Elements + offset]);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeind, inds, GL_STATIC_DRAW);

        PrimType[object] = type;
        NumElems[object] = sizeind;

        glBindVertexArray(0);
    }
}

// drawcolor stays the same — color is sent as a uniform, not a buffer
void drawcolor(GLuint object, GLuint color)
{
    glBindVertexArray(VAOs[object + color]);
    glDrawElements(PrimType[object], NumElems[object], GL_UNSIGNED_BYTE, 0);
    glBindVertexArray(0);
}

// And a function to draw with textures, similar to drawobject
void drawtexture(GLuint object, GLuint texture) 
{
	glBindTexture(GL_TEXTURE_2D, texture);
	glBindVertexArray(VAOs[object]);
	glDrawElements(PrimType[object], NumElems[object], GL_UNSIGNED_BYTE, 0);
	glBindVertexArray(0);
}

void drawobject(GLuint object) 
{
	glBindVertexArray(VAOs[object]);
	glDrawElements(PrimType[object], NumElems[object], GL_UNSIGNED_BYTE, 0);
	glBindVertexArray(0);
}

void loadteapot( std::string &path_to_teapot_obj) 
{
	FILE* fp;
	float x, y, z;
	int fx, fy, fz, ignore;
	int c1, c2;

	float minY = std::numeric_limits<float>::infinity(), minZ = std::numeric_limits<float>::infinity();
	float maxY = -std::numeric_limits<float>::infinity(), maxZ = -std::numeric_limits<float>::infinity();

	//fp = fopen(PATH_TO_TEAPOT_OBJ, "rb");
	fp = fopen(path_to_teapot_obj.c_str(), "rb");

	if (fp == NULL) 
	{
		std::cerr << "Error loading file: " << path_to_teapot_obj << std::endl;
		exit(-1);
	}

	while (!feof(fp)) {
		c1 = fgetc(fp);
		while (!(c1 == 'v' || c1 == 'f')) 
		{
			c1 = fgetc(fp);
			if (feof(fp))
				break;
		}
		c2 = fgetc(fp);

		if ((c1 == 'v') && (c2 == ' ')) 
		{
			fscanf(fp, "%f %f %f", &x, &y, &z);
			teapotVertices.push_back(glm::vec3(x, y, z));
			if (y < minY) minY = y;
			if (z < minZ) minZ = z;
			if (y > maxY) maxY = y;
			if (z > maxZ) maxZ = z;
		}
		else if ((c1 == 'v') && (c2 == 'n')) 
		{
			fscanf(fp, "%f %f %f", &x, &y, &z);
			teapotNormals.push_back(glm::normalize(glm::vec3(x, y, z)));
		}
		else if ((c1 == 'f'))
		{
			fscanf(fp, "%d//%d %d//%d %d//%d", &fx, &ignore, &fy, &ignore, &fz, &ignore);
			teapotIndices.push_back(fx - 1);
			teapotIndices.push_back(fy - 1);
			teapotIndices.push_back(fz - 1);
		}
	}

	fclose(fp); // Finished parsing
				// Recenter the teapot
				
	float avgY = (minY + maxY) / 2.0f - 0.02f;
	float avgZ = (minZ + maxZ) / 2.0f;
	for (unsigned int i = 0; i < teapotVertices.size(); ++i) 
	{
		glm::vec3 shiftedVertex = teapotVertices[i] - glm::vec3(0.0f, avgY, avgZ);
		teapotVertices[i] = shiftedVertex;
	}
	
	// Done loading teapot file, now bind it
	glBindVertexArray(teapotVAO);

	glBindBuffer(GL_ARRAY_BUFFER, teapotbuffers[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * teapotVertices.size(), &teapotVertices[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(0); // This allows usage of layout location 0 in the vertex shader
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ARRAY_BUFFER, teapotbuffers[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * teapotNormals.size(), &teapotNormals[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(1); // This allows usage of layout location 1 in the vertex shader
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, teapotbuffers[2]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * teapotIndices.size(), &teapotIndices[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

// Draws the teapot.
void drawteapot() 
{
	glBindVertexArray(teapotVAO);
	glDrawElements(GL_TRIANGLES, teapotIndices.size(), GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}

// This function pushes the specified matrix onto the modelview stack
void pushMatrix(glm::mat4 mat) 
{
	modelviewStack.push_back(glm::mat4(mat));
}

// This function pops a matrix from the modelview stack and assigns that to the matrix passed in
void popMatrix(glm::mat4& mat) 
{
	if (modelviewStack.size()) 
	{
		mat = glm::mat4(modelviewStack.back());
		modelviewStack.pop_back();
	}
	else 
	{ // Just to prevent an unwanted error
		mat = glm::mat4(1.0f);
	}
}

#endif
