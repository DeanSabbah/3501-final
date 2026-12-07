#version 330

in vec3 FragPos;
in vec2 Texcoord;

uniform sampler2D tex0;

out vec4 fragColor;

void main() {
    float ambient = 0.6;

    vec3 result = texture(tex0, Texcoord).rgb * ambient;

    fragColor = vec4(result, 1.0);
}