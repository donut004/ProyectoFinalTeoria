#version 330 core
out vec4 color;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;

struct DirLight {
	vec3 direction;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};
uniform DirLight dirLight;

// Función matemática para generar bloques de piedra (Voronoi)
float rockPattern(vec2 uv) {
    vec2 p = fract(uv * 6.0); // Cantidad de piedras
    vec2 id = floor(uv * 6.0);
    float minDist = 1.0;

    for (int y = -1; y <= 1; y++) {
        for (int x = -1; x <= 1; x++) {
            vec2 offset = vec2(float(x), float(y));
            // Ruido aleatorio basado en la posición
            vec2 h = fract(sin(vec2(dot(id + offset, vec2(127.1, 311.7)), 
                                    dot(id + offset, vec2(269.5, 183.3)))) * 43758.5453);
            float d = distance(offset + h, p);
            minDist = min(minDist, d);
        }
    }
    return minDist;
}

void main() {
    float pattern = rockPattern(TexCoords);
    
    // Color base gris piedra
    vec3 baseColor = vec3(1.0, 1.0, 1.0);
    // Oscurecemos las "grietas" (donde pattern es pequeño)
    vec3 rockColor = mix(vec3(0.1), vec3(0.6), smoothstep(0.08, 0.2, pattern));
    rockColor *= (0.9 + 0.1 * fract(sin(dot(TexCoords, vec2(12.9898, 78.233))) * 43758.5453));

    // Iluminación básica muy simple
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(-dirLight.direction); // Luz direccional fija
    vec3 ambient = dirLight.ambient *rockColor;

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = dirLight.diffuse *diff * rockColor;

    vec3 result = ambient + diffuse;
    
    color = vec4(result, 1.0); // +0.3 es luz ambiental
}