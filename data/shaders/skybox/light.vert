#version 330

// base vertex shader for lighting code
uniform mat4 modelMatrix;               // object -> world
uniform mat4 modelViewProjectionMatrix; // object -> clip

// position = 0, color = 1, normal = 2, texcoord = 3
in vec4 position;
in vec4 color;
in vec2 texcoord;

out vec2 Texcoord;
out vec3 FragPos;

void main() {
    Texcoord = texcoord;
    FragPos = (modelMatrix * position).xyz; // position in world space
    gl_Position = modelViewProjectionMatrix * position;
}