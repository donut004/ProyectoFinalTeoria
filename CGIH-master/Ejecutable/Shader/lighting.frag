#version 330 core

#define NUMBER_OF_POINT_LIGHTS 4

struct Material {
    vec3 ambient;
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
out vec4 color;

uniform vec3 viewPos;
uniform DirLight dirLight;
uniform PointLight pointLights[NUMBER_OF_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform Material material;
uniform int transparency;
uniform float time;
uniform bool ignorarNegro; 


// Prototipos (Deben coincidir exactamente con las definiciones abajo)
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
vec4 texColor = texture(material.diffuse, TexCoords);

if(ignorarNegro && texColor.r < 0.05 && texColor.g < 0.05 && texColor.b < 0.05) 
{
    discard; 
}
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 result;

    // 1. Luz Direccional (Sol)
    result = CalcDirLight(dirLight, norm, viewDir);

    // 2. Luces Puntuales
    for(int i = 0; i < NUMBER_OF_POINT_LIGHTS; i++)
    {
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    }
    
    // 3. Reflector (Spotlight)
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir);

    // Salida final con transparencia si es el lago
    if(transparency == 1) {
        vec3 Agua = vec3(0.0, 0.35, 0.7);
        vec3 viewDir = normalize(viewPos - FragPos);
        float fresnel = pow(1.0 - max(dot(viewDir, norm), 0.0), 3.0);

        vec3 reflector = vec3(0.6, 0.8, 1.0);
        vec3 agua = mix(Agua, reflector, fresnel);

        agua *= result;

        color = vec4(agua, 0.75);

    } else {
        color = vec4(result, 1.0);
    }

    if(color.a < 0.1)
        discard;
}

// --- DEFINICIÓN DE FUNCIONES ---

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

    vec2 coords = TexCoords;
    // Si es el lago, le damos movimiento a la textura
    if(transparency == 1) {
        coords.x += time * 0.05;
        coords.y += time * 0.02;
    }

    vec3 texColor = vec3(texture(material.diffuse, coords));
    vec3 ambient = light.ambient * texColor;
    vec3 diffuse = light.diffuse * diff * texColor;
    
    vec3 specColor = (transparency == 1) ? vec3(1.0) : vec3(texture(material.specular, TexCoords));
    vec3 specular = light.specular * spec * specColor;

    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    vec3 texColor = vec3(texture(material.diffuse, TexCoords));
    vec3 ambient = light.ambient * texColor;
    vec3 diffuse = light.diffuse * diff * texColor;
    vec3 specular = light.specular * spec * vec3(texture(material.specular, TexCoords));
    
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    
    vec3 texColor = vec3(texture(material.diffuse, TexCoords));
    vec3 ambient = light.ambient * texColor;
    vec3 diffuse = light.diffuse * diff * texColor;
    vec3 specular = light.specular * spec * vec3(texture(material.specular, TexCoords));
    
    return (ambient + diffuse + specular) * attenuation * intensity;
}