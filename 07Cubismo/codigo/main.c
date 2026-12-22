#define STB_IMAGE_IMPLEMENTATION

#include <math.h>
#include <stdio.h>
#include <glad/gl.h>
#include <stb_image.h>
#include <GLFW/glfw3.h>

typedef struct{
    GLfloat x;
    GLfloat y;
    GLfloat z;
}Vec3;

typedef struct{
    GLfloat x;
    GLfloat y;
}Vec2;

typedef struct{
    Vec3 cor;
    Vec2 tex;
}Punto;

void iguVe3(Vec3 * a, Vec3 * b){
    (*a).x = (*b).x;
    (*a).y = (*b).y;
    (*a).z = (*b).z;
}

void iguVe2(Vec2 * a, Vec2 * b){
    (*a).x = (*b).x;
    (*a).y = (*b).y;
}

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
        printf("No se pudo generar un contexto de GLFW correctamente\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(600, 600, "Otro cubo", NULL, NULL);

    if((*ventana) == NULL){
        printf("Hubo un error al crear la ventana\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent((*ventana));
    glfwSetWindowSizeCallback((*ventana), camTam);

    if(!gladLoadGL((GLADloadfunc)glfwGetProcAddress)){
        printf("Parece que no se pudieron iniciar las funciones de GLAD\n");
        glfwDestroyWindow((*ventana));
        glfwTerminate();
        return 1;
    }
    glViewport(0, 0, 600, 600);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    return 0;
}

int auxPro(unsigned int sombra, int num){
    int res;
    glCompileShader(sombra);
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Hubo un error con el shader #%d:\n\n%s", num, error);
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
    "   gl_Position = matriz * vec4(posVer, 1.0);\n"
    "   texPos = posTex;\n"
    "}";

    const char * codigoFragmen =
    "#version 330 core\n"
    "in vec2 texPos;\n"
    "out vec4 color;\n"
    "uniform sampler2D textura;\n"
    "void main(){\n"
    "   color = texture(textura, texPos);\n"
    "}";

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
        printf("Hubo un error al linkear el shader:\n\n%s", error);
        return 1;
    }
    return 0;
}

int creTex(unsigned int * tex, const char * nombre){
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, (*tex));

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int ancho, alto, colores;
    stbi_set_flip_vertically_on_load(1);
    unsigned char * texturaBruta = stbi_load(nombre, &ancho, &alto, &colores, 4);
    if(!texturaBruta){
        printf("No se pudo generar la textura con la ruta: %s", nombre);
        glDeleteTextures(1, tex);
        return 1;
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ancho, alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, texturaBruta);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(texturaBruta);
    return 0;
}

void auxCua(Punto pun[], int n, Vec3 p1, Vec3 p2, Vec3 p3, Vec3 p4, Vec2 tex[]){
    iguVe3(&pun[(n*6)+0].cor, &p1);
    iguVe2(&pun[(n*6)+0].tex, &tex[0]);

    iguVe3(&pun[(n*6)+1].cor, &p3);
    iguVe2(&pun[(n*6)+1].tex, &tex[2]);

    iguVe3(&pun[(n*6)+2].cor, &p2);
    iguVe2(&pun[(n*6)+2].tex, &tex[1]);

    iguVe3(&pun[(n*6)+3].cor, &p1);
    iguVe2(&pun[(n*6)+3].tex, &tex[0]);

    iguVe3(&pun[(n*6)+4].cor, &p4);
    iguVe2(&pun[(n*6)+4].tex, &tex[3]);

    iguVe3(&pun[(n*6)+5].cor, &p3);
    iguVe2(&pun[(n*6)+5].tex, &tex[2]);

}

void iniCua(Punto pun[], Vec3 centro, float ancho, float alto, float profundo){
    Vec3 dummy;
    Vec3 v[8];
    Vec2 puntos[4];
    int i;
    iguVe3(&dummy, &centro);
    dummy.x -= ancho/2;
    dummy.y += alto/2;
    dummy.z -= profundo/2;

    for(i = 0; i < 8; i++){
        iguVe3(&v[i], &dummy);
        switch(i){
            case 0:
            case 4:
                dummy.x+=ancho;
                break;
            case 1:
            case 5:
                dummy.y-=alto;
                break;
            case 2:
            case 6:
                dummy.x-=ancho;
                break;
            case 3:
                dummy.y+=alto;
                dummy.z+=profundo;
                break;        
            case 7:
                break;
        }
    }

    puntos[0].x = 0.0f;
    puntos[0].y = 1.0f;

    puntos[1].x = 1.0f;
    puntos[1].y = 1.0f;

    puntos[2].x = 1.0f;
    puntos[2].y = 0.0f;

    puntos[3].x = 0.0f;
    puntos[3].y = 0.0f;
    
    auxCua(pun, 0, v[0], v[1], v[2], v[3], puntos);
    auxCua(pun, 1, v[5], v[4], v[7], v[6], puntos);
    auxCua(pun, 2, v[4], v[0], v[3], v[7], puntos);
    auxCua(pun, 3, v[1], v[5], v[6], v[2], puntos);
    auxCua(pun, 4, v[4], v[5], v[1], v[0], puntos);
    auxCua(pun, 5, v[3], v[2], v[6], v[7], puntos);
}

void iniMem(unsigned int * vao, unsigned int * vbo){
    Vec3 centro = {0, 0, 0};
    Punto pun[36];

    iniCua(pun, centro, 1, 1, 1);
    
    glGenBuffers(1, vbo);
    glGenVertexArrays(1, vao);

    glBindVertexArray((*vao));
    glBindBuffer(GL_ARRAY_BUFFER,(*vbo));

    glBufferData(GL_ARRAY_BUFFER, sizeof(pun), pun, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Punto), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Punto), (void*)(sizeof(Vec3)));
    glEnableVertexAttribArray(1);
}

void camMat(float mat[], float t){
    float c = cosf(t);
    float s = sinf(t);
    mat[0] = c;
    mat[1] = -(powf(s, 2));
    mat[2] = -(s * c);
    mat[4] = 0;
    mat[5] = c;
    mat[6] = -s;
    mat[8] = s;
    mat[9] = s * c;
    mat[10] = powf(c, 2);
}

void iniMat(float mat[]){
    int i;
    for(i = 0; i < 16; i++){
        if(i % 5) mat[i] = 0;
        else      mat[i] = 1;
    }
}

void dibCua(){}

int main(){
    unsigned int vao, vbo, pro, tex1, tex2, tex3, tex4, tex5, tex6;
    int posM;
    float mat[16];
    float ahora, antes;
    GLFWwindow * ventana;

    if(creVen(&ventana)) return 1;
    if((crePro(&pro))||
        creTex(&tex1, "07Cubismo/texturas/tex1.png")||
        creTex(&tex2, "07Cubismo/texturas/tex2.png")||
        creTex(&tex3, "07Cubismo/texturas/tex3.png")||
        creTex(&tex4, "07Cubismo/texturas/tex4.png")||
        creTex(&tex5, "07Cubismo/texturas/tex5.png")||
        creTex(&tex6, "07Cubismo/texturas/tex6.png")
    ){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    iniMem(&vao, &vbo);
    iniMat(mat);

    posM = glGetUniformLocation(pro, "matriz");

    antes = glfwGetTime();

    glClearColor(95.0f/255.0f, 166.0f/255.0f, 81.0f/255.0f, 1.0f);

    while(!glfwWindowShouldClose(ventana)){
        preTec(ventana);
        ahora = glfwGetTime();
        if((ahora-antes) < 1.0f/60.0f) continue;
        antes = ahora;

        camMat(mat, antes);
        glUseProgram(pro);
        glUniformMatrix4fv(posM, 1, GL_FALSE, mat);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindVertexArray(vao);

        glBindTexture(GL_TEXTURE_2D, tex1);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindTexture(GL_TEXTURE_2D, tex2);
        glDrawArrays(GL_TRIANGLES, 6, 6);
        glBindTexture(GL_TEXTURE_2D, tex3);
        glDrawArrays(GL_TRIANGLES, 12, 6);
        glBindTexture(GL_TEXTURE_2D, tex4);
        glDrawArrays(GL_TRIANGLES, 18, 6);
        glBindTexture(GL_TEXTURE_2D, tex5);
        glDrawArrays(GL_TRIANGLES, 24, 6);
        glBindTexture(GL_TEXTURE_2D, tex6);
        glDrawArrays(GL_TRIANGLES, 30, 6);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteProgram(pro);
    glDeleteBuffers(1, &vbo);
    glDeleteTextures(1, &tex1);
    glDeleteTextures(1, &tex2);
    glDeleteTextures(1, &tex3);
    glDeleteTextures(1, &tex4);
    glDeleteTextures(1, &tex5);
    glDeleteTextures(1, &tex6);
    glDeleteVertexArrays(1, &vao);

    glfwDestroyWindow(ventana);
    glfwTerminate();

    return 0;
}