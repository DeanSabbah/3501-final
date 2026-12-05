#version 330

// base vertex shader for lighting code


uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 textureMatrix;
uniform mat4 modelViewProjectionMatrix;
uniform mat4 worldMatrix;
uniform mat4 viewMatrix;

in vec4 position;
in vec4 color;
in vec4 normal;
in vec2 texcoord;

out vec2 Texcoord;
out vec3 FragPos;
out vec3 Normal;

void main() {
    Texcoord = texcoord;
    FragPos = vec3((worldMatrix * position).xyz); // position in world space
    // Normal = vec3(0, 0, 0); // HACK: Using stupid hack, so no need to do math
    Normal = normalize((worldMatrix * vec4(normal.xyz, 0)).xyz); // normals in world space; note w=0
    // Normal = normalize(mat3(worldMatrix) * position.xyz);
    // Normal = normalize((worldMatrix * vec4(normalize(position.xyz), 0.0)).xyz);
    // Normal = normalize(modelViewProjectionMatrix * vec4(normal.xyz, 0.0)).xyz;
    gl_Position = modelViewProjectionMatrix * worldMatrix * position;
}
