#version 330 core
layout(points) in;
layout(triangle_strip, max_vertices = 128) out;

uniform float pointSize;
uniform float time;

// Noise functions for irregular surface
float hash(float n) {
    return fract(sin(n) * 753.5453123);
}

float noise(vec2 p) {
    return hash(p.x * 147.32 + p.y * 234.67);
}

// Generate normal for lighting
vec3 calculateNormal(vec3 p1, vec3 p2, vec3 p3) {
    vec3 u = p2 - p1;
    vec3 v = p3 - p1;
    return normalize(cross(u, v));
}

out vec3 fragNormal;
out vec3 fragPosition;

void main()
{
    vec4 center = gl_in[0].gl_Position;
    
    // Create a more spherical meteor with irregular surface
    int slices = 12;
    int stacks = 8;
    float radius = pointSize;
    
    // Generate vertices for the meteor sphere
    for (int i = 0; i < stacks; i++) {
        float phi1 = float(i) / float(stacks) * 3.14159;
        float phi2 = float(i + 1) / float(stacks) * 3.14159;
        
        for (int j = 0; j <= slices; j++) {
            float theta1 = float(j) / float(slices) * 2.0 * 3.14159;
            float theta2 = float(j + 1) / float(slices) * 2.0 * 3.14159;
            
            // Add surface irregularities
            float noise1 = 0.8 + noise(vec2(phi1, theta1)) * 0.4;
            float noise2 = 0.8 + noise(vec2(phi1, theta2)) * 0.4;
            float noise3 = 0.8 + noise(vec2(phi2, theta1)) * 0.4;
            float noise4 = 0.8 + noise(vec2(phi2, theta2)) * 0.4;
            
            // Calculate vertices
            vec4 v1 = center + vec4(
                sin(phi1) * cos(theta1) * radius * noise1,
                sin(phi1) * sin(theta1) * radius * noise1,
                cos(phi1) * radius * noise1,
                0.0
            );
            
            vec4 v2 = center + vec4(
                sin(phi1) * cos(theta2) * radius * noise2,
                sin(phi1) * sin(theta2) * radius * noise2,
                cos(phi1) * radius * noise2,
                0.0
            );
            
            vec4 v3 = center + vec4(
                sin(phi2) * cos(theta1) * radius * noise3,
                sin(phi2) * sin(theta1) * radius * noise3,
                cos(phi2) * radius * noise3,
                0.0
            );
            
            vec4 v4 = center + vec4(
                sin(phi2) * cos(theta2) * radius * noise4,
                sin(phi2) * sin(theta2) * radius * noise4,
                cos(phi2) * radius * noise4,
                0.0
            );
            
            // Calculate normals for lighting
            vec3 n1 = calculateNormal(v1.xyz, v2.xyz, v3.xyz);
            vec3 n2 = calculateNormal(v2.xyz, v3.xyz, v4.xyz);
            
            // Emit first triangle
            fragNormal = n1;
            fragPosition = v1.xyz;
            gl_Position = v1;
            EmitVertex();
            
            fragNormal = n1;
            fragPosition = v2.xyz;
            gl_Position = v2;
            EmitVertex();
            
            fragNormal = n1;
            fragPosition = v3.xyz;
            gl_Position = v3;
            EmitVertex();
            
            EndPrimitive();
            
            // Emit second triangle
            fragNormal = n2;
            fragPosition = v2.xyz;
            gl_Position = v2;
            EmitVertex();
            
            fragNormal = n2;
            fragPosition = v3.xyz;
            gl_Position = v3;
            EmitVertex();
            
            fragNormal = n2;
            fragPosition = v4.xyz;
            gl_Position = v4;
            EmitVertex();
            
            EndPrimitive();
        }
    }
}