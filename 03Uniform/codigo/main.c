#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <math.h>

void camTam(GLFWwindow * ventana, int ancho, int alto){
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

    (*ventana) = glfwCreateWindow(600, 600, "Uniformes", NULL, NULL);

    if((*ventana) == NULL){
        printf("No se pudo iniciar la ventana\n");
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

int auxPro(unsigned int sombra, int num){
    int res;
    glCompileShader(sombra);
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Hubo un error al compilar el shader %d:\n\n%s", num, error);
        return 1;
    }
    return 0;
}

int crePro(unsigned int * PRO){
    unsigned int sombraVertice, sombraFragmen;

    const char * codigoVertice = 
    "#version 330 core\n"
    "uniform vec2 pos1;\n"    
    "uniform vec2 pos2;\n"    
    "uniform vec2 pos3;\n"    
    "void main(){\n"
    "   if     (gl_VertexID == 0) gl_Position = vec4(pos1, 0.0, 1.0);\n"
    "   else if(gl_VertexID == 1) gl_Position = vec4(pos2, 0.0, 1.0);\n"
    "   else if(gl_VertexID == 2) gl_Position = vec4(pos3, 0.0, 1.0);\n"
    "}\0";
    
    
    const char * codigoFragmen =
    "#version 330 core\n"
    "out vec4 color;\n"
    "void main(){\n"
    "   color = vec4(235.0/255, 123.0/255, 217.0/255, 1.0);\n"
    "}\0";

    sombraVertice = glCreateShader(GL_VERTEX_SHADER);
    sombraFragmen = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(sombraVertice, 1, &codigoVertice, NULL);
    glShaderSource(sombraFragmen, 1, &codigoFragmen, NULL);

    if((auxPro(sombraVertice, 1)) || (auxPro(sombraFragmen, 2))) return 1;

    (*PRO) = glCreateProgram();
    glAttachShader((*PRO), sombraVertice);
    glAttachShader((*PRO), sombraFragmen);
    glLinkProgram((*PRO));

    int res;
    glGetProgramiv((*PRO), GL_LINK_STATUS, &res);
    if(!res){
        char error[512];
        glGetProgramInfoLog((*PRO), 512, NULL, error);
        printf("Hubo un error al linkear el programa:\n\n%s", error);
        return 1;
    }
    glDeleteShader(sombraVertice);
    glDeleteShader(sombraFragmen);
    return 0;
}

void memMen(unsigned int * VBO, unsigned int * VAO){
    float vacio[] = {0.0f, 0.0f, 0.0f};
    glGenBuffers(1, VBO);
    glGenVertexArrays(1, VAO);

    glBindVertexArray((*VAO));
    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));
    glBufferData(GL_ARRAY_BUFFER, sizeof(vacio), vacio, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

int main(){
    GLFWwindow * ventana;
    unsigned int PRO, VAO, VBO;
    int pos1, pos2, pos3;
    if(creVen(&ventana)) return 1;
    if(crePro(&PRO)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    pos1 = glGetUniformLocation(PRO, "pos1");
    pos2 = glGetUniformLocation(PRO, "pos2");
    pos3 = glGetUniformLocation(PRO, "pos3");

    memMen(&VBO, &VAO);
    glViewport(0, 0, 600, 600);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    float originales [3][2] = {{0.0f, 0.5f}, {-sqrtf(3)/4.0f, -0.25f},{sqrtf(3)/4.0f, -0.25f}};
    float dummy, x, y;
    float angulo, antes, ahora;
    antes = glfwGetTime();
    while(!glfwWindowShouldClose(ventana)){
        ahora = glfwGetTime();
        if(ahora-antes < 1.0f/60.0f) continue;
        else antes = ahora;
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(PRO);
        angulo = glfwGetTime();

        dummy = originales[0][0];
        x = (cosf(angulo) * dummy) - (sinf(angulo) * originales[0][1]);
        y = (sinf(angulo) * dummy) + (cosf(angulo) * originales[0][1]);
        glUniform2f(pos1, x, y);

        dummy = originales[1][0];
        x = (cosf(angulo) * dummy) - (sinf(angulo) * originales[1][1]);
        y = (sinf(angulo) * dummy) + (cosf(angulo) * originales[1][1]);
        glUniform2f(pos2,  x, y);

        dummy = originales[2][0];
        x = (cosf(angulo) * dummy) - (sinf(angulo) * originales[2][1]);
        y = (sinf(angulo) * dummy) + (cosf(angulo) * originales[2][1]);
        glUniform2f(pos3,  x, y);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteProgram(PRO);

    glfwDestroyWindow(ventana);
    glfwTerminate();
    return 0;
}