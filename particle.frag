#version 330 core
out vec4 FragColor;

in vec2 fragCoord;
in float particleLife;

void main()
{
    // Circular particle with soft edges
    float dist = length(fragCoord);
    if (dist > 1.0) discard;
    
    float alpha = (1.0 - dist) * particleLife;
    
    // Different color schemes based on particle lifetime
    vec3 color;
    if (particleLife > 0.8) {
        // Very bright white/blue for spawn effect
        color = mix(vec3(1.0, 1.0, 1.0), vec3(0.7, 0.8, 1.0), (1.0 - particleLife) * 5.0);
    } else if (particleLife > 0.5) {
        // Yellow/orange for mid-life
        color = mix(vec3(1.0, 1.0, 0.8), vec3(1.0, 0.7, 0.3), (0.8 - particleLife) * 3.0);
    } else {
        // Red for end of life
        color = mix(vec3(1.0, 0.5, 0.1), vec3(0.8, 0.2, 0.05), (0.5 - particleLife) * 2.0);
    }
    
    // Spawn effect particles are brighter
    if (particleLife > 0.8) {
        color *= 1.5;
        alpha *= 1.2;
    }
    
    FragColor = vec4(color, alpha);
}