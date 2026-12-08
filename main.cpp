#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp> 

//Vertex Shader
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 P;
uniform mat4 V;
void main() {
    gl_Position = P * V * vec4(aPos, 1.0f);
}
)";

//Fragmentation Shader
const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
}
)";

glm::mat4 perspective_projection(float l, float r, float b, float t, float n, float f) {
    float eq_1 = ((2 * n) / (r - l));
    float eq_2 = ((r + l) / (r - l));
    float eq_3 = ((2 * n) / (t - b));
    float eq_4 = ((t + b) / (t - b));
    float eq_5 = - ((f + n) / (f - n));
    float eq_6 = - ((2 * f * n) / (f - n));

    glm::mat4 perspective_matrix = glm::transpose(glm::mat4(
        eq_1, 0, eq_2, 0,
        0, eq_3, eq_4, 0,
        0, 0, eq_5, eq_6,
        0, 0, -1, 0
    ));
    return perspective_matrix;
}

glm::mat4 fov_projection(float phi, float aspect_ratio, float n, float f) {
    //phi is in radians
    float c = (1.0f / (std::tan(phi / 2.0f)));
    float eq_1 = (c / aspect_ratio);
    float eq_2 = -((f + n) / (f - n));
    float eq_3 = -((2 * f * n) / (f - n));

    glm::mat4 fov_matrix = glm::transpose(glm::mat4(
        eq_1, 0, 0, 0,
        0, c, 0, 0,
        0, 0, eq_2, eq_3,
        0, 0, -1, 0
    ));
    return fov_matrix;
}

glm::mat4 view_transformation(glm::vec3 camera,
                                glm::vec3 target,
                                glm::vec3 up) {

    glm::vec3 view_vector = glm::normalize(camera - target);
    glm::vec3  r = - glm::normalize(glm::cross(view_vector, up));
    glm::vec3  u = glm::cross(view_vector, r);

    //In RTR4 (equation 4.20), they use t instead of the camera c.
    glm::mat4 view_matrix = glm::transpose(glm::mat4(
        r[0], r[1], r[2], -glm::dot(camera, r),
        u[0], u[1], u[2], -glm::dot(camera, u),
        view_vector[0], view_vector[1], view_vector[2], -glm::dot(camera, view_vector),
        0.0f, 0.0f, 0.0f, 1.0f
    ));

    return view_matrix;
}

int main(void) {

    glm::vec3 cameraPos = glm::vec3(1.0f, 1.0f, 3.0f);
    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::mat4 view;
    view = view_transformation(cameraPos, cameraTarget, cameraUp);

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    /* Create a windowed mode window and its OpenGL context */
    int window_width = 640;
    int window_height = 480;
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "Hello World", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, window_width, window_height);

    //Fragment Shader
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    //Vertex Shader
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);


    float vertices[] = {
        -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,
        0.5f,  0.5f, -0.5f,
        0.5f,  0.5f,  0.5f
    };

    unsigned int indices[] = {
        0, 1, 2,  2, 3, 0,   // bottom (y = -0.5)
        5, 6, 7,  7, 4, 5,   // top    (y = +0.5)
        0, 1, 6,  6, 5, 0,   // back   (z = -0.5)
        3, 2, 7,  7, 4, 3,   // front  (z = +0.5)
        0, 3, 4,  4, 5, 0,   // left   (x = -0.5)
        1, 2, 7,  7, 6, 1    // right  (x = +0.5)
    };

    //VAO
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //VBO
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    //EBO
    unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //program init
    unsigned int program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int Ploc = glGetUniformLocation(program, "P");
    int Vloc = glGetUniformLocation(program, "V");

    //view frustum parameters
    float l = -1.0f;
    float r = 1.0f;
    float b = -0.75f;
    float t = 0.75f;
    float n = 1.0f;
    float f = 10.0f;

    glm::mat4 P_sym = perspective_projection(l, r, b, t, n, f);
    glm::mat4 P_asym = perspective_projection(l + 0.5f, r + 0.5f, b + 0.2f, t + 0.2f, n, f); 
    
    //w = t - b and d = n, as defined in RTR4, p. 97-98
    float phi = 2.0f * std::atan((t - b) / (2.0f * n));
    float aspect_ratio = 4.0f / 3.0f;
    glm::mat4 P_fov = fov_projection(phi, aspect_ratio, n, f);
    
    glm::mat4* P = &P_sym;

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    //Loop
    while (!glfwWindowShouldClose(window)) {

        //Input
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) P = &P_sym;
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) P = &P_asym;
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) P = &P_fov;

        glClearColor(0.0f, 0.0f, 0.0f, 0.0f); //black
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDepthFunc(GL_LESS);

        glUseProgram(program);
        glUniformMatrix4fv(Ploc, 1, GL_FALSE, glm::value_ptr(*P));
        glUniformMatrix4fv(Vloc, 1, GL_FALSE, glm::value_ptr(view));
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}