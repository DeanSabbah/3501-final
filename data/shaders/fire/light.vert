#version 330

// base vertex shader for lighting code

uniform mat4 modelViewProjectionMatrix;
uniform mat4 worldMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 texcoord;

out vec2 varyingtexcoord;
out vec3 FragPos;
out vec3 Normal;

void main() {
    varyingtexcoord = vec2(texcoord.x, texcoord.y);
    FragPos = vec3((worldMatrix * position).xyz); // position in world space
    Normal = vec3(0, 0, 0); // HACK: Using stupid hack, so no need to do math
    // Normal = normalize((worldMatrix * vec4(normal.xyz, 0)).xyz); // normals in world space; note w=0
    // Normal = normalize(mat3(worldMatrix) * position.xyz);
    // Normal = normalize((worldMatrix * vec4(normalize(position.xyz), 0.0)).xyz);
    // Normal = normal;
    gl_Position = modelViewProjectionMatrix * worldMatrix * position;
}
