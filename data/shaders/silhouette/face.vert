#version 330

uniform mat4 MVP;

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texcoord;

out vec2 varyingtexcoord;

void main() {
    varyingtexcoord = texcoord;
    gl_Position = MVP * position;
}
