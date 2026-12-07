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

    float fade = 1.0-(1.0/phaseLen)*mod(t+phaseLen*myfrag.phase,phaseLen);

    float tex = texture(texture0,uv).a;
    outputColor = vec4(vec3(0.0), tex * fade); // Black particles with alpha from texture
    // outputColor = vec4(1.0, 1.0, 1.0, tex * fade); // Testing with white particles
}
