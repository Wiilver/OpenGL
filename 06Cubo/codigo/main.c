#define STB_IMAGE_IMPLEMENTATION

#include <math.h>
#include <stdio.h>
#include <glad/gl.h>
#include <stb_image.h>
#include <GLFW/glfw3.h>
#include <stdlib.h>

typedef struct{
    float x, y, z;
}Ver3;

typedef struct{
    float x, y;
}Ver2;

typedef struct{
    Ver3 pos;
    Ver2 tex;
}Punto;

typedef struct{
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
    unsigned int v4;
    unsigned int v5;
    unsigned int v6;
}Cuadrado;

void cheTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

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

    (*ventana) = glfwCreateWindow(600, 600, "Cubo", NULL, NULL);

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
    glViewport(0, 0, 600, 600);
    glEnable(GL_DEPTH_TEST);
    return 0;
}

int auxPro(unsigned int sombra, int num){
    int res;
    glCompileShader(sombra);
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Hubo un error al compilar el shader #%d:\n\n%s", num, error);
        return 1;
    }
    return 0;
}

int crePro(unsigned int * pro){
    unsigned int sombraVertice, sombraFragmen;
    const char * codigoVertice = 
    "#version 330 core\n"
    "layout (location = 0) in vec3 posVer;\n"
    "layout (location = 1) in vec2 posTex;\n"
    "out vec2 texPos;\n"
    "uniform mat4 matriz;\n"
    "void main(){\n"
    "   gl_Position = matriz * vec4(posVer, 1.0f);\n"
    "   texPos = posTex;\n"
    "}\0";

    const char * codigoFragmen =
    "#version 330 core\n"
    "out vec4 color;\n"
    "in vec2 texPos;\n"
    "uniform sampler2D textura;\n"
    "void main(){\n"
    "   color = texture(textura, texPos);\n"
    "}\0";

    sombraVertice = glCreateShader(GL_VERTEX_SHADER);
    sombraFragmen = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(sombraVertice, 1, &codigoVertice, NULL);
    glShaderSource(sombraFragmen, 1, &codigoFragmen, NULL);

    if((auxPro(sombraVertice, 1)) || (auxPro(sombraFragmen, 2))) return 1;

    (*pro) = glCreateProgram();
    glAttachShader((*pro), sombraVertice);
    glAttachShader((*pro), sombraFragmen);
    glLinkProgram((*pro));

    glDeleteShader(sombraVertice);
    glDeleteShader(sombraFragmen);

    int res;
    glGetProgramiv((*pro), GL_LINK_STATUS, &res);
    if(!res){
        char error[512];
        glGetProgramInfoLog((*pro), 512, NULL, error);
        printf("Hubo un error al linkear el programa:\n\n%s", error);
        return 1;
    }
    return 0;
}

int creTex(unsigned int * tex){
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, (*tex));

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int ancho, alto, colores;
    stbi_set_flip_vertically_on_load(1);
    unsigned char * texturaBruta = stbi_load("06Cubo/texturas/textura.jpg", &ancho, &alto, &colores, 0);
    
    if(!texturaBruta){
        printf("No se pudo cargar la textura\n");
        stbi_image_free(texturaBruta);
        return 1;
    }
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, texturaBruta);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(texturaBruta);
    return 0;
}

void igualarVer3(Ver3 * a, Ver3 * b){
    (*a).x = (*b).x;
    (*a).y = (*b).y;
    (*a).z = (*b).z;
}

void auxCub(Punto ** cubo, Ver3 centro, float ancho, float alto, float profundo, int n){
    int i, j;
    Ver3 punto = {centro.x-ancho/2, centro.y+alto/2, centro.z-profundo/2};
    Ver3 puntos[8];
    for(i = 0; i < 8; i++){
        igualarVer3(&puntos[i], &punto);
        switch(i){
            case 0:
            case 4:
                punto.x += ancho;
                break;
            case 1:
            case 5:
                punto.y -= alto;
                break;
            case 2:
            case 6:
                punto.x -= ancho;
                break;
            case 3:
                punto.z+=profundo;
                punto.y+=alto;
                break;
            case 7:
                igualarVer3(&puntos[i], &punto);
                break;
        }
    }
}

void iniMem(unsigned int * ebo, unsigned int * vao, unsigned int * vbo){
    Punto cubo [12] = {
        {{-0.5,  0.5,  0.5}, {0, 1}},//0 Cuad
        {{ 0.5,  0.5,  0.5}, {1, 1}},//1 Tria
        {{ 0.5, -0.5,  0.5}, {1, 0}},//2 Esterlla
        {{-0.5, -0.5,  0.5}, {0, 0}},//3 Circulo
        
        {{ 0.5,  0.5, -0.5}, {0, 1}},//4 Cuad
        {{-0.5,  0.5, -0.5}, {1, 1}},//5 Tria
        {{-0.5, -0.5, -0.5}, {1, 0}},//6 Estrella
        {{ 0.5, -0.5, -0.5}, {0, 0}},//7 Circulo

        {{-0.5,  0.5, -0.5}, {0, 0}},//8 Circulo
        {{-0.5, -0.5, -0.5}, {0, 1}},//9 Cuad

        {{ 0.5,  0.5, -0.5}, {1, 0}},//10Estrella
        {{ 0.5, -0.5, -0.5}, {1, 1}},//11Triang
    };
    //C E T C O E
    Cuadrado vertices [6]= {
        { 0,  2,  1,  0,  3,  2},//Frontal
        { 0, 10,  1,  0,  8, 10},//Arriba
        { 0,  6,  5,  0,  3,  6},//Izqu
        { 4,  6,  5,  4,  7,  6},//Atras
        { 4,  2,  1,  4,  7,  2},//Derecha
        { 9,  2, 11,  9,  3,  2},//Abajo
    };

    glGenBuffers(1, vbo);
    glGenBuffers(1, ebo);
    glGenVertexArrays(1, vao);

    glBindVertexArray((*vao));

    glBindBuffer(GL_ARRAY_BUFFER, (*vbo));
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubo), cubo, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, (*ebo));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Punto), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Punto), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void iniMat(float mat[]){
    int i;
    for(i = 0; i < 16; i++){
        if(i%5) mat[i] = 0;
        else mat[i] = 1;
    }
}

void camMat(float mat[], float t){
    float c = cosf(t);
    float s = sinf(t);
    mat[0] = c;
    mat[1] = 0;
    mat[2] = -s;
    mat[4] = -(powf(s, 2));
    mat[5] = c;
    mat[6] = -(s * c);
    mat[8] = c * s;
    mat[9] = s;
    mat[10] = powf(c, 2);
}

int main(){
    unsigned int pro, tex, ebo, vao, vbo;
    float matriz[16];
    float antes, ahora;
    int posM;
    GLFWwindow * ventana;

    if(creVen(&ventana)) return 1;
    glClearColor(80.0f/255.0f, 56.0f/255.0f, 105.0f/255.0f, 1.0f);

    if((crePro(&pro)) || (creTex(&tex))){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }

    iniMem(&ebo, &vao, &vbo);
    iniMat(matriz);

    posM = glGetUniformLocation(pro, "matriz");

    antes = glfwGetTime();

    while(!glfwWindowShouldClose(ventana)){
        cheTec(ventana);

        ahora = glfwGetTime();
        if((ahora - antes) < 1.0f/60) continue; 
        antes = ahora;
        
        camMat(matriz, ahora);
        glUseProgram(pro);
        glUniformMatrix4fv(posM, 1, GL_FALSE, matriz);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, tex);
        
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteProgram(pro);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteVertexArrays(1, &vao);

    glfwDestroyWindow(ventana);
    glfwTerminate();

    return 0;
}