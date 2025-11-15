#version 330 core
out vec4 FragColor;

in vec3 fragNormal;
in vec3 fragPosition;

uniform float time;
uniform vec3 viewPos;

// Material properties (matching your asteroid code)
const vec3 mat_specular = vec3(1.0, 1.0, 1.0);
const vec3 mat_diffuse = vec3(0.5, 0.5, 0.5);
const vec3 mat_emission = vec3(0.1, 0.1, 0.0);
const float mat_shininess = 50.0;

// Simple noise for surface variation
float hash(float n) {
    return fract(sin(n) * 753.5453123);
}

float noise(vec3 p) {
    return hash(p.x * 147.32 + p.y * 234.67 + p.z * 367.43);
}

void main()
{
    // Normalize the normal
    vec3 normal = normalize(fragNormal);
    
    // Light properties (directional light)
    vec3 lightDir = normalize(vec3(0.5, 0.8, 0.6));
    vec3 viewDir = normalize(viewPos - fragPosition);
    vec3 reflectDir = reflect(-lightDir, normal);
    
    // Surface variation for rocky appearance
    vec3 surfacePos = fragPosition * 4.0;
    float surfaceNoise = noise(surfacePos);
    vec3 rockyDiffuse = mat_diffuse * (0.7 + surfaceNoise * 0.3);
    
    // Phong lighting model
    float ambient = 0.3;
    float diffuse = max(dot(normal, lightDir), 0.0);
    float specular = pow(max(dot(viewDir, reflectDir), 0.0), mat_shininess);
    
    // Combine lighting
    vec3 ambientColor = rockyDiffuse * ambient;
    vec3 diffuseColor = rockyDiffuse * diffuse;
    vec3 specularColor = mat_specular * specular;
    
    vec3 finalColor = ambientColor + diffuseColor + specularColor + mat_emission;
    
    // Add some meteor-like features
    // Small hot spots (like re-entry heating)
    float heat = noise(fragPosition * 8.0 + time);
    if (heat > 0.8) {
        float heatIntensity = (heat - 0.8) * 5.0;
        vec3 heatColor = mix(vec3(1.0, 0.5, 0.2), vec3(1.0, 0.8, 0.3), heatIntensity);
        finalColor = mix(finalColor, heatColor, heatIntensity * 0.3);
    }
    
    FragColor = vec4(finalColor, 1.0);
}