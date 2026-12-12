#version 330

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in float phase;
layout(location = 3) in float id;

out VS_OUT {
    float phase;
    float id;
} vs_out;

uniform float t;
uniform float phaseLen;
uniform mat4 modelViewProjectionMatrix;

void main() {
    // float g = 3.0;
    float speed = 3.0;

    float ext = mod(t + phaseLen * phase, phaseLen);

    vec3 animatedPos = position;
    animatedPos.xz += ext * speed * normal.xz;

    animatedPos.y += ext * speed * normal.y;

    vs_out.phase = phase;
    vs_out.id = id;
    gl_Position = modelViewProjectionMatrix * vec4(animatedPos, 1.0);
}