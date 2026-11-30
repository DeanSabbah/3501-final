#version 330

// base vertex shader for lighting code

uniform mat4 modelViewProjectionMatrix;
uniform mat4 worldMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

in vec4 position;
in vec3 normal;
in vec2 texcoord;

out vec2 varyingtexcoord;
out vec3 FragPos;
out vec3 Normal; 

void main() {
    varyingtexcoord = vec2(texcoord.x, texcoord.y);
    FragPos = vec3((worldMatrix * position).xyz); // position in world space
    // Normal = normalize((worldMatrix * vec4(normal.xyz,0)).xyz); // normals in world space; note w=0
    Normal = normalize((worldMatrix * vec4(normalize(position.xyz), 0.0)).xyz);
    gl_Position = projectionMatrix * viewMatrix * worldMatrix * position;
}
