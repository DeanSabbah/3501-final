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
uniform mat4 modelViewProjectionMatrix; // set by OF, already includes the node transform (ofMultMatrix in draw)

void main() {
    float g = 2.0;
    float speed = 0.05;

    float ext = mod(t + phaseLen * phase, phaseLen);

    float lateral = sin(ext * 1.5707963);

    vec3 animatedPos = position;
    animatedPos.xz += speed * normal.xz * lateral;

    animatedPos.y += speed * abs(normal.y) * g * ext * ext;

    vs_out.phase = phase;
    vs_out.id = id;
    gl_Position = modelViewProjectionMatrix * vec4(animatedPos, 1.0);
}