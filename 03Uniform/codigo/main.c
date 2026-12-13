#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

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
    
}

int main(){

    return 0;
}