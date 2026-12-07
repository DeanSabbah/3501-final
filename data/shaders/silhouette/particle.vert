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
    float g = 1.0;
    float speed = 0.05;

    float ext = mod(t + phaseLen * phase, phaseLen);
    // Magic numbers are determined usning desmos 😭
    float func = (pow(phase - 1.56, 3) * 0.75 + 2.45) * ext; // Hopefully will move particles in a S like motion

    vec3 animatedPos = position;
    animatedPos.xz += speed * normal.xz * func;

    animatedPos.y += speed * normal.y * g * ext * ext;

    vs_out.phase = phase;
    vs_out.id = id;
    gl_Position = modelViewProjectionMatrix * vec4(animatedPos, 1.0);
}