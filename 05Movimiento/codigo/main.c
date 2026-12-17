#define STB_IMAGE_IMPLEMENTATION

#include <math.h>
#include <stdio.h>
#include <glad/gl.h>
#include <stb_image.h>
#include <GLFW/glfw3.h>

void camTam(GLFWwindow * ventana, int ancho, int alto){
    glViewport(0, 0, ancho, alto);
}

void cheTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

int creVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("Hubo un error a la hora de crear un contexto de glfw");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(600, 600, "Triangulo perruno", NULL, NULL);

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
    return 0;
}

int creTex(unsigned int * tex){
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, (*tex));

    //Simplemente es como se rellena la textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    //Solo se usan mipmaps cuando se hace mas chica la textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int ancho, alto, colores;
    stbi_set_flip_vertically_on_load(1);
    unsigned char * texturaBruta = stbi_load("05Movimiento/texturas/textura.jpg", &ancho, &alto, &colores, 0);
    if(texturaBruta){
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, texturaBruta);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(texturaBruta);
        return 0;
    }
    stbi_image_free(texturaBruta);
    printf("No se pudo generar la textura correctamente\n");
    return 1;    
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

int crePro(unsigned int * programa){
    unsigned int sombraVertice, sombraFragmen;
    const char * codigoVertice = 
    "#version 330 core\n"
    "layout (location = 0) in vec2 posTex;\n"
    "out vec2 texPos;\n"
    
    "uniform vec2 pos1;\n"
    "uniform vec2 pos2;\n"
    "uniform vec2 pos3;\n"

    "void main(){\n"
    "   if(gl_VertexID == 0) gl_Position = vec4(pos1, 0.0, 1.0);\n"
    "   if(gl_VertexID == 1) gl_Position = vec4(pos2, 0.0, 1.0);\n"
    "   if(gl_VertexID == 2) gl_Position = vec4(pos3, 0.0, 1.0);\n"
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
        printf("Hubo un error al linkear el programa:\n\n%s", error);
        return 1;
    }
    return 0;
}

void iniMem(unsigned int * VBO, unsigned int * VAO){
    float datos [] = {
        0.0f, 0.0f,
        0.5f, 1.0f,
        1.0f, 0.0f
    };

    glGenBuffers(1, VBO);
    glGenVertexArrays(1, VAO);

    glBindVertexArray((*VAO));
    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));

    glBufferData(GL_ARRAY_BUFFER, sizeof(datos), datos, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)(0 * sizeof(float)));

    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

int main(){
    int pos1, pos2, pos3;
    unsigned int tex, pro, VAO, VBO;
    float ahora, antes, senT, cosT, x, y, dummy;
    GLFWwindow * ventana;
    if(creVen(&ventana)) return 1;
    
    if((creTex(&tex)) || crePro(&pro)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }

    iniMem(&VBO, &VAO);

    pos1 = glGetUniformLocation(pro, "pos1");
    pos2 = glGetUniformLocation(pro, "pos2");
    pos3 = glGetUniformLocation(pro, "pos3");

    float ori[3][2] = {{0.0f, 0.5f}, {-sqrtf(3)/4.0f, -0.25f},{sqrtf(3)/4.0f, -0.25f}};
    glClearColor(55.0f/255.0f, 106.0f/255.0f, 53.0f/255.0f, 1.0f);
    antes = glfwGetTime();
    while(!glfwWindowShouldClose(ventana)){
        ahora = glfwGetTime();
        if((ahora - antes) < (1.0f/60.0f)) continue;
        antes = ahora;
        cheTec(ventana);
        
        glClear(GL_COLOR_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, tex);
        glUseProgram(pro);

        senT = sinf(ahora);
        cosT = cosf(ahora);

        dummy = ori[0][0];
        x = (cosT * dummy) - (senT * ori[0][1]);
        y = (senT * dummy) + (cosT * ori[0][1]);
        glUniform2f(pos1, x, y);

        dummy = ori[1][0];
        x = (cosT * dummy) - (senT * ori[1][1]);
        y = (senT * dummy) + (cosT * ori[1][1]);
        glUniform2f(pos2, x, y);

        dummy = ori[2][0];
        x = (cosT * dummy) - (senT * ori[2][1]);
        y = (senT * dummy) + (cosT * ori[2][1]);
        glUniform2f(pos3, x, y);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }
    glDeleteProgram(pro);
    glDeleteBuffers(1, &VBO);
    glDeleteTextures(1, &tex);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(ventana);
    glfwTerminate();

    return 0;
}