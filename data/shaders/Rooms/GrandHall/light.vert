#version 330

// base vertex shader for lighting code
uniform mat4 modelMatrix;
uniform mat4 modelViewProjectionMatrix;

in vec4 position;
in vec4 color;
in vec3 normal;
in vec2 texcoord;

out vec2 Texcoord;
out vec3 FragPos;
out vec3 Normal;

void main() {
    Texcoord = texcoord;
    FragPos = (modelMatrix * position).xyz; // position in world space
    Normal = mat3(transpose(inverse(modelMatrix))) * normal; // normals in world space
    gl_Position = modelViewProjectionMatrix * position;
}
