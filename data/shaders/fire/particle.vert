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
uniform mat4 MVP;

void main() {

    // Animate position using normal and time

    float g = 2; // slow motion

	float speed = 0.05;

    float ext = mod(t + 4.0 * phase, 4.0);
    vec3 animatedPos = position + speed * 4.0 * normal * ext;
    animatedPos.y += speed * g * ext * ext;
    //animatedPos.y += speed * g * ext; // start with upwards velocity

    vs_out.phase = phase;
    vs_out.id = id;
    gl_Position = MVP * vec4(animatedPos, 1.0);
}