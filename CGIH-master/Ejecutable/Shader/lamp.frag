#version 330 core
out vec4 color;

// Esta línea es CRUCIAL, debe coincidir exactamente con el nombre en C++
uniform vec3 colorPersonalizado;

void main()
{
    // En lugar de vec4(1.0) (que es blanco), usamos la variable que envías
    color = vec4(colorPersonalizado, 1.0f); 
}