#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D diffuseTexture;
uniform float time; // ¡Súper importante!
uniform vec3 viewPos;

void main() {
    // 1. EFECTO DE MOVIMIENTO
    vec2 movingCoords = TexCoords;
    movingCoords.x += sin(time * 0.5) * 0.02;
    movingCoords.y += cos(time * 0.5) * 0.02;

    // 2. COLOR BASE DEL AGUA
    vec4 texColor = texture(diffuseTexture, movingCoords);
    
    // Mezclamos con un azul "Hyrule"
    vec3 waterColor = mix(texColor.rgb, vec3(0.0, 0.4, 0.7), 0.6);

    // 3. ILUMINACIÓN ESPECULAR
    vec3 lightPos = vec3(0.0, 10.0, 0.0);
    vec3 lightColor = vec3(1.0, 1.0, 1.0);
    
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  
    
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64);
    vec3 specular = 0.5 * spec * lightColor; 

    // 4. RESULTADO FINAL CON TRANSPARENCIA (0.4)
    FragColor = vec4(waterColor + specular, 0.4);
}