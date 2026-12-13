#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
}Vertice;

typedef struct{
    Vertice vertice1;
    Vertice vertice2;
    Vertice vertice3;
}Triangulo;

void camTam(GLFWwindow * ventana, int ancho, int alto){
    glViewport(0, 0, ancho, alto);
}

void manTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

int iniVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("No se pudieron iniciar las funciones de GLFW\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(600, 600, "Esta es la prueba de pc", NULL, NULL);
    if((*ventana) == NULL){
        printf("No se pudo crear la ventana\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent((*ventana));
    glfwSetWindowSizeCallback((*ventana), camTam);

    if(!gladLoadGL((GLADloadfunc)glfwGetProcAddress)){
        printf("No se pudieron iniciar las funciones de GLAD\n");
        glfwDestroyWindow((*ventana));
        glfwTerminate();
        return 1;
    }
    return 0;
}

int cheCom(unsigned int * shader){
    int res;
    glGetShaderiv((*shader), GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog((*shader), 512, NULL, error);
        printf("Ocurrio un error al compilar un shader:\n\n%s", error);
        return 1;
    }
    return 0;
}

int iniSha(unsigned int * programa){
    const char * verticeCodigo = 
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";

    const char * fragmenCodigo = 
        "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\n\0";

    unsigned int verticeShader, fragmenShader;
    verticeShader = glCreateShader(GL_VERTEX_SHADER);
    fragmenShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(verticeShader, 1, &verticeCodigo, NULL);
    glShaderSource(fragmenShader, 1, &fragmenCodigo, NULL);

    glCompileShader(verticeShader);
    if(cheCom(&verticeShader)) return 1;

    glCompileShader(fragmenShader);
    if(cheCom(&fragmenShader)) return 1;

    (*programa) = glCreateProgram();
    glAttachShader((*programa), verticeShader);
    glAttachShader((*programa), fragmenShader);
    glLinkProgram((*programa));

    int res;
    glGetProgramiv((*programa), GL_LINK_STATUS, &res);
    if(!res){
        char error[512];
        glGetProgramInfoLog((*programa), 512, NULL, error);
        printf("Hubo un error al linkear los shaders:\n\n%s", error);
        return 1;
    }
    glDeleteShader(verticeShader);
    glDeleteShader(fragmenShader);
    return 0;
}

void iniMem(unsigned int * VAO, unsigned int * VBO){
    Triangulo triangulos[4] = {{{-.75, .25, 0},{-.25, .25, 0},{-.5, .75, 0}},
                               {{ .25, .25, 0},{ .75, .25, 0},{ .5, .75, 0}},
                               {{-.75,-.75, 0},{-.25,-.75, 0},{-.5,-.25, 0}},
                               {{ .25,-.75, 0},{ .75,-.75, 0},{ .5,-.25, 0}}};
    glGenBuffers(1, VBO);
    glGenVertexArrays(1, VAO);

    glBindVertexArray((*VAO));
    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangulos), triangulos, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertice), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

int main(){
    unsigned int programa, VAO, VBO;
    GLFWwindow * ventana;
    if(iniVen(&ventana)) return 1;
    if(iniSha(&programa)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    iniMem(&VAO, &VBO);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

    while(!glfwWindowShouldClose(ventana)){
        manTec(ventana);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(programa);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawArrays(GL_TRIANGLES, 3, 3);
        glDrawArrays(GL_TRIANGLES, 6, 3);
        glDrawArrays(GL_TRIANGLES, 9, 3);


        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(programa);

    glfwDestroyWindow(ventana);
    glfwTerminate();
    return 0;
}