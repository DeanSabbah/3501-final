#version 330

uniform sampler2D tex0;
uniform float t;
uniform float length;
uniform float fade;
uniform bool sensitive;

in vec2 uv;
out vec4 outputColor;

void main() {
    vec3 col = texture(tex0, uv).rgb;

    // Black pixels stay black, everything else flashes white then fades back
    if (col.r + col.g + col.b > 0.01) {
        float flash = 1.0 - smoothstep(length - fade, length, t);   // 1 -> 0, same as now
        if (sensitive)
            flash *= 0.35 * smoothstep(0.0, 0.25, t);               // Max 35% white, eased in over 0.25s
        col = mix(col, vec3(1.0), flash);
    }

    outputColor = vec4(col, 1.0);
}
