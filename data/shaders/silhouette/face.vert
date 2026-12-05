#version 330

uniform mat4 modelViewProjectionMatrix; // set by OF

// Locations bound by ofShader::bindDefaults(): position = 0, normal = 2, texcoord = 3
in vec4 position;
in vec3 normal;
in vec2 texcoord;

out vec2 varyingtexcoord;

void main() {
    varyingtexcoord = texcoord;
    gl_Position = modelViewProjectionMatrix * position;
}
