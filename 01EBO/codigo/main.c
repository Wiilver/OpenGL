#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
}Vertice;

void leeTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

void tamVen(GLFWwindow * ventana, int ancho, int alto){
    glViewport(0, 0, ancho, alto);
}

int creVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("No se pudo iniciar un contexto de GLFW\n");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(600, 600, "Esto sera un cuadrado", NULL, NULL);    

    if((*ventana)==NULL){
        printf("No se pudo crear la ventana\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent((*ventana));
    glfwSetWindowSizeCallback((*ventana), tamVen);

    if(!gladLoadGL((GLADloadfunc)glfwGetProcAddress)){
        printf("No se pudieron iniciar las funciones de GLAD\n");
        glfwDestroyWindow((*ventana));
        glfwTerminate();
        return 1;
    }
    return 0;
}

int cheSom(unsigned int sombra){
    int res;
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Ocurrio un error al compilar el shader:\n\n%s", error);
        return 1;
    }
    return 0;
}

int crePro(unsigned int * programa){
    unsigned int sombraVertice, sombraFragmen;
    const char * codigoVertice =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";
    const char * codigoFragmen =
        "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\n\0";

    sombraVertice = glCreateShader(GL_VERTEX_SHADER);
    sombraFragmen = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(sombraVertice, 1, &codigoVertice, NULL);
    glShaderSource(sombraFragmen, 1, &codigoFragmen, NULL);

    glCompileShader(sombraVertice);
    if(cheSom(sombraVertice)) return 1;

    glCompileShader(sombraFragmen);
    if(cheSom(sombraFragmen)) return 1;

    (*programa) = glCreateProgram();
    glAttachShader((*programa), sombraVertice);
    glAttachShader((*programa), sombraFragmen);
    glLinkProgram((*programa));

    glDeleteShader(sombraVertice);
    glDeleteShader(sombraFragmen);

    int res;
    glGetProgramiv((*programa), GL_LINK_STATUS, &res);
    if(!res){
        char error[512];        
        glGetProgramInfoLog((*programa), 512, NULL, error);
        printf("Hubo un error al linkear los shaders:\n\n%s", error);
        return 1;
    }
    return 0;
}

void iniMem(unsigned int * VAO, unsigned int * VBO, unsigned int * EBO){
    Vertice cuadrado [4] = {
        {-.75, .75, 0},
        { .75, .75, 0},
        {-.75,-.75, 0},
        { .75,-.75, 0}};

    unsigned int indices [6] = {
        0,1,2,
        1,2,3
    };

    glGenBuffers(1, VBO);
    glGenBuffers(1, EBO);
    glGenVertexArrays(1, VAO);

    //Adjuntar el VAO realmente puede solo hacerse una vez, pero es buena
    //practica hacerlo en cada render para el caso en que tengamos mas
    glBindVertexArray((*VAO));
    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));
    glBufferData(GL_ARRAY_BUFFER, sizeof(cuadrado), cuadrado, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, (*EBO));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertice), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

int main(){
    unsigned int VAO, VBO, EBO, programa;
    GLFWwindow * ventana;
    if(creVen(&ventana)) return 1;
    if(crePro(&programa)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    iniMem(&VAO, &VBO, &EBO);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

    while(!glfwWindowShouldClose(ventana)){
        leeTec(ventana);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(programa);
        glBindVertexArray(VAO);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(programa);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(ventana);
    glfwTerminate();
    return 0;
}