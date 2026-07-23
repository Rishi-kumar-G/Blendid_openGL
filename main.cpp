#include <iostream>
#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "Camera.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


//for gl maths
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;
//using namespace glm;

#define WINDOW_WIDTH 800.0f
#define WINDOW_HEIGHT 600.0f   

// ---------- Callbacks ----------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

float cubeVertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
};

float mixValue = 0.2f;
float xScale = 1.0f;
float yScale = 1.0f;
float zScale = 1.0f;
float xAngle = 00.0f;
float yAngle = 00.0f;
float zAngle = 00.0f;


float viewX = 0.0f;
float viewY = 0.0f;
float viewZ = -3.0f;



bool firstMouse = true;
float lastX = 400, lastY = 300;
float yaw = -90.0f; 
float pitch = 0.0f;

float fov = 45.0f;

Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));


void updateAngle(unsigned int transformLoc,float xAngle,float yAngle,float zAngle) {
    glm::mat4 trans = glm::mat4(1.0f);
    trans = glm::rotate(trans, glm::radians(xAngle), glm::vec3(0.0, 0.0, 1.0));

    trans = glm::rotate(trans, glm::radians(yAngle), glm::vec3(1.0, 0.0, 0.0));
    trans = glm::rotate(trans, glm::radians(zAngle), glm::vec3(0.0, 1.0, 0.0));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));
}

void translateobject(unsigned int transformLoc, float xAngle, float yAngle, float zAngle) {
    glm::mat4 trans = glm::mat4(1.0f);
    trans = glm::rotate(trans, glm::radians(xAngle), glm::vec3(0.0, 0.0, 1.0));

    trans = glm::rotate(trans, glm::radians(yAngle), glm::vec3(1.0, 0.0, 0.0));
    trans = glm::rotate(trans, glm::radians(zAngle), glm::vec3(0.0, 1.0, 0.0));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));
}


// ---------- Window / GLAD initialization ----------
GLFWwindow* initWindow(int width, int height, const char* title)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (window == NULL)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return NULL;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "Failed to initialize GLAD" << endl;
        return NULL;
    }

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    return window;
}

// Creates a VAO/VBO pair for a simple 3-float-per-vertex layout (position only)
// and returns the VAO ID. VBO ID is written to the outVBO out-parameter if not null.
unsigned int setupVertexData(const float* vertices, size_t verticesSize,const unsigned int*indices,size_t indeicesSize, unsigned int* outVBO = nullptr)
{
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verticesSize, vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indeicesSize, indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //// color attribute
    //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    //glEnableVertexAttribArray(1);
    //texture attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Unbind VAO first so subsequent buffer calls elsewhere don't accidentally
    // modify this VAO's state.
    glBindVertexArray(0);

    if (outVBO)
        *outVBO = VBO;

    return VAO;
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}

unsigned int loadTexture(const char* filename) {
    //texture image linking
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load and generate the texture
    int width, height, nrChannels;
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture\n";
        std::cout << "Reason: " << stbi_failure_reason() << std::endl;
    }
    stbi_image_free(data);

    return texture;
}

void renderTriangle(GLFWwindow* window,unsigned int shaderProgram, const float* vertices,size_t verticesSize, int vertexCount, const unsigned int* indices, unsigned int VAO) {


    float timeValue = glfwGetTime();
    float greenValue = (sin(timeValue) / 2.0f) + 0.5f;
    float redValue = (cos(timeValue) / 2.0f) + 0.5f;
    float blueValue = (cos(timeValue+0.5) / 2.0f) + 0.5f;
   
    

   
	unsigned int texture1 = loadTexture("container.jpg");
	unsigned int texture2 = loadTexture("sunflower.jpg");

    int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
	int vertextOffset = glGetUniformLocation(shaderProgram, "offset");
    glUseProgram(shaderProgram);
    glUniform4f(vertexColorLocation, redValue, greenValue, blueValue, 1.0f);
	glUniform1f(vertextOffset, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glBindVertexArray(VAO);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


    return;

}

void renderCube(GLFWwindow* window, unsigned int shaderProgram, const float* vertices, size_t verticesSize, int vertexCount, const unsigned int* indices, unsigned int VAO) {


    float timeValue = glfwGetTime();
    float greenValue = (sin(timeValue) / 2.0f) + 0.5f;
    float redValue = (cos(timeValue) / 2.0f) + 0.5f;
    float blueValue = (cos(timeValue + 0.5) / 2.0f) + 0.5f;

    glm::mat4 trans = glm::mat4(1.0f);

    trans = glm::rotate(trans, timeValue * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    glm::vec3 cubePositions[] = {
        glm::vec3(0.0f,  0.0f,  0.0f),
        glm::vec3(2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),
        glm::vec3(1.5f,  2.0f, -2.5f),
        glm::vec3(1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
            };



    unsigned int texture1 = loadTexture("container.jpg");
    unsigned int texture2 = loadTexture("sunflower.jpg");

    int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
    int vertextOffset = glGetUniformLocation(shaderProgram, "offset");
    int transfomrLoc = glGetUniformLocation(shaderProgram, "transform");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");

    glUseProgram(shaderProgram);
    glUniform4f(vertexColorLocation, redValue, greenValue, blueValue, 1.0f);
    glUniform1f(vertextOffset, 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glBindVertexArray(VAO);


   

    const float radius = 10.0f;
    float camX = sin(glfwGetTime()) * radius;
    float camZ = cos(glfwGetTime()) * radius;

 


    for (unsigned int i = 0; i < 10; i++)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, cubePositions[i]);
        float angle = 0.0f;
        if (i % 3 == 0) {
            angle = 20.0f * i;
        }
        else {
            angle = 20.0f * i ;

        }

        model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
        
        glUniformMatrix4fv(transfomrLoc, 1, GL_FALSE, glm::value_ptr(model));

        glDrawArrays(GL_TRIANGLES, 0, 36);
    }


    return;

}

void processInput(GLFWwindow* window, Shader shader)
{
	shader.use();
    glfwSetCursorPosCallback(window, mouse_callback);

    glfwSetScrollCallback(window, scroll_callback);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.ProcessKeyboard(FORWARD, 0.1f);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, 0.1f);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, 0.1f);

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, 0.1f);

}


void updateUniformValue(unsigned int shaderId, const char* uniformName, float value) {
	glUseProgram(shaderId);
	int uniformLocation = glGetUniformLocation(shaderId, uniformName);
	if (uniformLocation != -1) {
		glUniform1f(uniformLocation, value);
	}
	else {
		std::cerr << "Uniform " << uniformName << " not found in shader program." << std::endl;
	}
}

void setupCamera(Shader shader) {
    shader.use();
    glm::mat4 view = camera.GetViewMatrix();
   

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(fov), WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);

    int modelLoc = glGetUniformLocation(shader.ID, "view");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(view));


    int projectionLoc = glGetUniformLocation(shader.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
}


// ---------- Render loop ----------
void renderLoop(GLFWwindow* window)
{

    float vertices[] = {
        // positions          // colors           // texture coords
         0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
         0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
        -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
    };

    float verticesTriangle[] = {
        // positions          // colors           // texture coords
         0.75f,  0.75f, 0.0f,   1.0f, 0.0f, 0.0f,   2.0f, 2.0f,   // top right
         0.75f,  0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   2.0f, 0.0f,   // bottom right
         0.5f,   0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
         0.5f,  0.75f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 2.0f    // top left 
    };

    unsigned int indices[] = {
            0, 1, 3, // first triangle
            1, 2, 3  // second triangle
    };

    //unsigned int VAO_T1 = setupVertexData(verticesT1, sizeof(verticesT1), indices, sizeof(indices));
    unsigned int VAO_T2 = setupVertexData(cubeVertices, sizeof(cubeVertices), indices, sizeof(indices));
    unsigned int VAO_TRIANGLE = setupVertexData(verticesTriangle, sizeof(verticesTriangle), indices, sizeof(indices));

    

    Shader shader_VertexColors = Shader("vsColor.vs", "fsColor.fs");
    Shader shader_Vertex = Shader("vsColor.vs", "fsColor.fs");


	shader_VertexColors.use();
    //glUniform1i(glGetUniformLocation(shader_VertexColors.ID, "texture1"), 0);
	updateUniformValue(shader_VertexColors.ID, "texture1", 0);
    updateUniformValue(shader_VertexColors.ID, "texture2", 1);

    updateUniformValue(shader_Vertex.ID, "texture1", 0);
    updateUniformValue(shader_Vertex.ID, "texture2", 1);
	updateUniformValue(shader_Vertex.ID, "mixValue", mixValue);
 
    unsigned int transformLoc = glGetUniformLocation(shader_VertexColors.ID, "transform");
  

    glEnable(GL_DEPTH_TEST);

    
	//Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));


    
    while (!glfwWindowShouldClose(window))
    {


        processInput(window, shader_Vertex);
        // Clear the screen
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);   // Background color
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//process all the projection matrices and view matricies

        setupCamera(shader_Vertex);

        //renderTriangle(window, shader_VertexColors.ID, vertices, sizeof(vertices), 6, indices,VAO_T2);
        //renderTriangle(window, shader_VertexColors.ID, verticesTriangle, sizeof(verticesTriangle), 6, indices, VAO_T2);
        //renderTriangle(window, shader_Vertex.ID, verticesTriangle, sizeof(verticesTriangle), 6, indices, VAO_TRIANGLE);
        //renderCube(window,)
        renderCube(window, shader_Vertex.ID, cubeVertices, sizeof(cubeVertices), 36, indices, VAO_T2);


        glUseProgram(0);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}


// ---------- Main ----------
int main()
{
    printf("Hello, World!\n");


    GLFWwindow* window = initWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "LearnOpenGL");
    if (window == NULL) 
        return -1;
    
    int nrAttributes;

    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    cout << "Maximum nr of vertex attributes supported: " << nrAttributes << endl;

    renderLoop(window);

    glfwTerminate();
    return 0;
}