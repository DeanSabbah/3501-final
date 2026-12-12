#version 330
in GS_OUT {
    vec2 uv;
    float phase;
    float id;
} myfrag;

out vec4 outputColor;

uniform float t;
uniform float phaseLen;
uniform sampler2D texture0;

void main() {
    vec2 uv = myfrag.uv;

    outputColor = vec4(0, 0, 139.0/255.0, texture(texture0, uv).a);
}