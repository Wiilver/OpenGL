#include <stdio.h>
#include <glad/gl.h>
#include <stb_image.h>
#include <GLFW/glfw3.h>

int creVen(GLFWwindow ** ventana){
    if(!glfwInit()){
        printf("Hubo un error a la hora de crear un contexto de glfw");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    

    return 0;
}

int main(){
    return 0;
}