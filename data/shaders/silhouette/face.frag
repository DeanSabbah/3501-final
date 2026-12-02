#version 330

in vec2 varyingtexcoord;

uniform sampler2D tex0;

out vec4 fragColor;

void main() {
    fragColor = vec4(1, 1, 1, texture(tex0, varyingtexcoord).a);
}

