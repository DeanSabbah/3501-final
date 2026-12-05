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
uniform int depthOnly; // 1 = depth pre-pass: only write depth for the bright core of the flame

void main() {

    float fade = 1.0-(1.0/phaseLen)*mod(t+phaseLen*myfrag.phase,phaseLen);

    vec2 uv = myfrag.uv;

    outputColor = texture(texture0,uv/4); // why divide uv by 4?
    outputColor.a = fade;

    if (depthOnly == 1) {
        // Texture is a JPG (no alpha), so use brightness to decide what counts as "solid" flame
        float intensity = max(max(outputColor.r, outputColor.g), outputColor.b) * fade;
        if (intensity < 0.35) discard;
    }
}
