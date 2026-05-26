#version 330 core
layout (location = 0) in vec3 aPos;       // Posición del vértice
layout (location = 1) in vec2 aTexCoords; // Coordenadas de textura
layout (location = 2) in vec3 aNormal;    // Normales para iluminación

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;

void main() {
    // Enviamos las coordenadas de textura al Fragment Shader
    TexCoords = aTexCoords;
    
    // Calculamos la posición del fragmento en el mundo para la iluminación
    
    
    // Transformamos las normales para que siempre apunten hacia arriba
    Normal = mat3(transpose(inverse(model))) * aNormal;
    
    // Posición final en pantalla
    

    gl_Position = projection * view * pos;
    vec3 animatedPos = position;

// Olas
animatedPos.y += sin(position.x * 8.0 + time * 3.0) * 0.15;
animatedPos.y += cos(position.z * 8.0 + time * 2.5) * 0.15;

vec4 pos = model * vec4(animatedPos, 1.0);
FragPos = vec3(pos);
gl_Position = projection * view * pos;