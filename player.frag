#version 330 core
out vec4 FragColor;

uniform vec3 color;
uniform bool isBullet;

void main() {
    if (isBullet) {
        // For bullets, use yellow color
        FragColor = vec4(0.0, 0.0, 1.0, 1.0);
    } else {
        // For player, use the color uniform (cyan)
        FragColor = vec4(color, 1.0);
    }
}