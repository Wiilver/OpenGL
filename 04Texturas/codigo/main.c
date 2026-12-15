#define STB_IMAGE_IMPLEMENTATION

#include <stdio.h>
#include <glad/gl.h>
#include <stb_image.h>
#include <GLFW/glfw3.h>

void camTam(GLFWwindow * ventana, int ancho, int alto){
    glViewport(0, 0, ancho, alto);
}

void preTec(GLFWwindow * ventana){
    if(glfwGetKey(ventana, GLFW_KEY_ESCAPE)){
        glfwSetWindowShouldClose(ventana, 1);
    }
}

int auxPro(unsigned int sombra, int num){
    glCompileShader(sombra);
    int res;
    glGetShaderiv(sombra, GL_COMPILE_STATUS, &res);
    if(!res){
        char error[512];
        glGetShaderInfoLog(sombra, 512, NULL, error);
        printf("Hubo un error al compilar el shader numero %d:\n\n%s", num, error);
        return 1;
    }
    return 0;
}

int creVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("No se pudo iniciar un contexto de GLFW");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    (*ventana) = glfwCreateWindow(600, 600, "Una textura rancia", NULL, NULL);
    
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
    glViewport(0, 0, 600, 600);
    return 0;
}

int creTex(unsigned int * tex){
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, (*tex));
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int alto, ancho, nColores;
    stbi_set_flip_vertically_on_load(1);  
    unsigned char * datos = stbi_load("04Texturas/texturas/textura.jpg", &ancho, &alto, &nColores, 0);

    if(datos){
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, datos);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        printf("No se pudo generar la textura\n");
        return 1;
    }
    stbi_image_free(datos);
    return 0;
}

int crePro(unsigned int * PRO){
    unsigned int sombraVertice, sombraFragmen;
    const char * codigoVertice = 
    "#version 330 core\n"
    "layout (location = 0) in vec2 pos;\n"
    "layout (location = 1) in vec3 col;\n"
    "layout (location = 2) in vec2 tex;\n"
    "out vec3 color;\n"
    "out vec2 textura;\n"
    "void main(){\n"
    "   gl_Position = vec4(pos, 0.0, 1.0);\n"
    "   color = col;\n"
    "   textura = tex;\n"
    "}\0";

    const char * codigoFragmen =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 color;"
    "in vec2 textura;\n"
    "uniform sampler2D nuestraTextura;\n"
    "void main(){\n"
    "   FragColor = texture(nuestraTextura, textura);\n"
    "}\0";

    sombraVertice = glCreateShader(GL_VERTEX_SHADER);
    sombraFragmen = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(sombraVertice, 1, &codigoVertice, NULL);
    glShaderSource(sombraFragmen, 1, &codigoFragmen, NULL);

    if((auxPro(sombraVertice, 1)) || (auxPro(sombraFragmen, 2))){
        glDeleteShader(sombraVertice);
        glDeleteShader(sombraFragmen);
        return 1;
    }
    (*PRO) = glCreateProgram();
    glAttachShader((*PRO), sombraVertice);
    glAttachShader((*PRO), sombraFragmen);
    glLinkProgram((*PRO));

    glDeleteShader(sombraVertice);
    glDeleteShader(sombraFragmen);

    int res;
    glGetProgramiv((*PRO), GL_LINK_STATUS, &res);
    if(!res){
        char error[512];
        glGetProgramInfoLog((*PRO), 512, NULL, error);
        printf("Hubo un error al linkear el programa:\n\n%s", error);
        return 1;
    }
    return 0;
}

void iniMem(unsigned int * VAO, unsigned int * VBO, unsigned int * EBO){
    float vertices[] = {
         0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
         0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f
    };

    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };

    glGenBuffers(1, VBO);
    glGenBuffers(1, EBO);
    glGenVertexArrays(1, VAO);

    glBindVertexArray((*VAO));

    glBindBuffer(GL_ARRAY_BUFFER, (*VBO));
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, (*EBO));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

int main(){
    GLFWwindow * ventana;
    unsigned int tex, VAO, VBO, EBO, PRO;
    if(creVen(&ventana)) return 1;
    if(crePro(&PRO)){
        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }
    iniMem(&VAO, &VBO, &EBO);
    if(creTex(&tex)){
        glDeleteProgram(PRO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteVertexArrays(1, &VAO);

        glfwDestroyWindow(ventana);
        glfwTerminate();
        return 1;
    }

    glClearColor(135.0f/255.0f, 189.0f/255.0f, 214.0f/255.0f, 1.0f);

    while(!glfwWindowShouldClose(ventana)){
        preTec(ventana);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindTexture(GL_TEXTURE_2D, tex);
        glUseProgram(PRO);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(ventana);
        glfwPollEvents();
    }

    glDeleteProgram(PRO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);


    return 0;
}