#version 330 core
layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

uniform float pointSize;
uniform float life;

in vec2 gPos[];

out vec2 fragCoord;
out float particleLife;

void main()
{
    vec4 center = gl_in[0].gl_Position;
    float size = pointSize * life; // Particles shrink as they die
    
    // Emit a quad for each particle
    vec4 positions[4];
    positions[0] = center + vec4(-size, -size, 0.0, 0.0);
    positions[1] = center + vec4(size, -size, 0.0, 0.0);
    positions[2] = center + vec4(-size, size, 0.0, 0.0);
    positions[3] = center + vec4(size, size, 0.0, 0.0);
    
    vec2 coords[4];
    coords[0] = vec2(-1.0, -1.0);
    coords[1] = vec2(1.0, -1.0);
    coords[2] = vec2(-1.0, 1.0);
    coords[3] = vec2(1.0, 1.0);
    
    for (int i = 0; i < 4; i++) {
        gl_Position = positions[i];
        fragCoord = coords[i];
        particleLife = life;
        EmitVertex();
    }
    
    EndPrimitive();
}