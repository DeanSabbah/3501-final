#version 330

in vec2 varyingtexcoord;

uniform sampler2D tex0;

out vec4 fragColor;

void main() {
    vec4 tex = texture(tex0, varyingtexcoord);
    if (tex.a < 0.01) discard;
    fragColor = tex;
}
