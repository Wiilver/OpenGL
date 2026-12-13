#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

typedef struct{
    GLfloat x;
    GLfloat y;
}Vertice;

typedef struct{
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
    unsigned int v4;
    unsigned int v5;
    unsigned int v6;
}Cuadrado;

void preTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

void camTam(GLFWwindow * ventana, int ancho, int alto){
    glViewport(0, 0, ancho, alto);
}

int creVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("Hubo un error al tratar de iniciar un contexto de GLFW\n");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(650, 650, "Snake", NULL, NULL);

    if((*ventana) == NULL){
        printf("Hubo un error al crear la ventana\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent((*ventana));
    glfwSetWindowSizeCallback((*ventana), camTam);

    if(!gladLoadGL((GLADloadfunc)glfwGetProcAddress)){
        printf("Hubo un error al iniciar las funciones de GLAD\n");
        glfwDestroyWindow((*ventana));
        glfwTerminate();
        return 1;
    }
    return 0;
}

int auxCom(unsigned int sombra){
    int res;
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Hubo un error al compilar un shader:\n\n%s", error);
        return 1;
    }
    return 0;
}

int crePro(unsigned int * programa, int modo){
    unsigned int sombraVertice, sombraFragmen;
    char * cambio;
    switch(modo){
        case 0:
            cambio = 
                "#version 330 core\n"
                "out vec4 FragColor;\n"
                "void main()\n"
                "{\n"
                "   FragColor = vec4((25.0/255.0), (50.0/255.0), (115.0/255.0), 1.0);\n"
                "}\n\0";
            break;
        case 1:
            cambio =
                "#version 330 core\n"
                "out vec4 FragColor;\n"
                "void main()\n"
                "{\n"
                "   FragColor = vec4((28.0/255.0), (62.0/255.0), (150.0/255.0), 1.0);\n"
                "}\n\0";
            break;
        case 2:
            cambio =
                "#version 330 core\n"
                "out vec4 FragColor;\n"
                "void main()\n"
                "{\n"
                "   FragColor = vec4((47.0/255.0), (87.0/255.0), (209.0/255.0), 1.0);\n"
                "}\n\0";
            break;
        case 3:
            cambio =
                "#version 330 core\n"
                "out vec4 FragColor;\n"
                "void main()\n"
                "{\n"
                "   FragColor = vec4((138.0/255.0), (23.0/255.0), (43.0/255.0), 1.0);\n"
                "}\n\0";
            break;
    }

    const char * codigoVertice=
        "#version 330 core\n"
        "layout (location = 0) in vec2 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
        "}\0";

    const char * codigoFragmen= cambio;

    sombraVertice = glCreateShader(GL_VERTEX_SHADER);
    sombraFragmen = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(sombraVertice, 1, &codigoVertice, NULL);
    glShaderSource(sombraFragmen, 1, &codigoFragmen, NULL);

    glCompileShader(sombraVertice);
    if(auxCom(sombraVertice)) return 1;

    glCompileShader(sombraFragmen);
    if(auxCom(sombraFragmen)) return 1;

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

int iniPro(unsigned int * programa, int modo, GLFWwindow * ventana){
    if(crePro(programa, modo)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    return 0;
}

void creVer(Vertice ver [], int ancho, int alto){
    int i, j;
    GLdouble x;
    GLdouble y = 1.0f;
    for(i = 0; i <= alto; i++){
        x = -1.0f;
        for(j = 0; j <= ancho; j++){
            ver[(ancho + 1) * i + j].x = x;
            ver[(ancho + 1) * i + j].y = y;
            x += 2.0f/ancho;
        }
        y -= 2.0f/alto;
    }
}

void creInd(Cuadrado cuad [], int ancho, int alto){
    int i, j;
    for(i = 0; i < alto; i++){
        for(j = 0; j < ancho; j++){
            cuad[ancho * i + j].v1 = j + i * (ancho + 1);
            cuad[ancho * i + j].v2 = j + i * (ancho + 1) + 1;
            cuad[ancho * i + j].v3 = j + i * (ancho + 1) + ancho + 1;
            cuad[ancho * i + j].v4 = j + i * (ancho + 1) + 1;
            cuad[ancho * i + j].v5 = j + i * (ancho + 1) + ancho + 1;
            cuad[ancho * i + j].v6 = j + i * (ancho + 1) + ancho + 2;
        }
    }
}

void creMem(unsigned int * VBO, unsigned int * VAO, unsigned int * EBO){
    int alto = 8, ancho = 8;
    Vertice ver [(ancho+1)*(alto+1)];
    Cuadrado cuad [ancho * alto];
    creVer(ver, ancho, alto);
    creInd(cuad, ancho, alto);

    glGenBuffers(1, VBO);
    glGenBuffers(1, EBO);
    glGenVertexArrays(1, VAO);

    glBindVertexArray((*VAO));
    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));
    glBufferData(GL_ARRAY_BUFFER, sizeof(ver), ver, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, (*EBO));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cuad), cuad, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertice), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void dibCua(unsigned int pro, int pos){
    glUseProgram(pro);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(pos*sizeof(Cuadrado)));
}

int main(){
    unsigned int cuerpo, cabeza, cola, manzan, VAO, VBO, EBO;
    GLFWwindow * ventana;
    
    if(creVen(&ventana)) return 1;

    if(iniPro(&cuerpo, 0, ventana)) return 1;
    if(iniPro(&cabeza, 1, ventana)) return 1;
    if(iniPro(&cola  , 2, ventana)) return 1;
    if(iniPro(&manzan, 3, ventana)) return 1;
    creMem(&VBO, &VAO, &EBO);

    glClearColor((66.0f/255.0f), (117.0f/255.0f), (58.0f/255.0f), 1.0f);

    while(!glfwWindowShouldClose(ventana)){
        preTec(ventana);

        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);

        dibCua(cola, 0);
        dibCua(cuerpo, 1);
        dibCua(cabeza, 2);
        dibCua(manzan, 3);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(cuerpo);
    glDeleteProgram(cabeza);
    glDeleteProgram(manzan);
    glDeleteProgram(cola);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(ventana);
    glfwTerminate();

    return 0;
}