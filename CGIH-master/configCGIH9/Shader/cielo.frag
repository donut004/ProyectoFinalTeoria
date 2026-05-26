#version 330 core
out vec4 FragColor;
in vec3 TexCoords; // Usamos las posiciones como coordenadas

void main() {
    // Normalizamos la altura para el degradado
    vec3 dir = normalize(TexCoords);
    float t = 0.5 * (normalize(TexCoords).y + 1.0);
    
    // Color de arriba (Zenith) y color de abajo (Horizonte)
    vec3 skyColor = vec3(0.0, 0.4, 0.8); // Azul profundo
    vec3 horizonColor = vec3(0.7, 0.8, 1.0); // Azul claro/blanco
    FragColor = vec4(mix(horizonColor, skyColor, t), 1.0);
}