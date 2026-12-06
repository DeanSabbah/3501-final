#version 330

in vec2 Texcoord;

uniform sampler2D tex0;

out vec4 fragColor;

void main() {
    vec4 tex = texture(tex0, Texcoord);
    if (tex.a < 0.01) discard;
    fragColor = tex;
}
