#version 330

uniform sampler2D tex0;

uniform float aspect;
uniform float time;
uniform float maxZoom;
uniform float maxStretch;
uniform float maxBlur;

in vec2 uv;
flat in vec2  stretchDir;
flat in float closeness;
flat in float offCentre;

out vec4 outputColor;

vec2 toScreen(vec2 t) { return (t - 0.5) * vec2(aspect, 1.0); }
vec3 sampleScene(vec2 p) { return texture(tex0, clamp(p / vec2(aspect, 1.0) + 0.5, 0.0, 1.0)).rgb; }

void main() {
    float c = closeness * closeness;
    vec2 d = stretchDir;

    vec2 p = toScreen(uv) / (1.0 + maxZoom * c + 0.03 * c * sin(time * 6.0));

    // Squash towards the silhouette, anchored at the opposite screen edge
    float s = maxStretch * c * offCentre;
    vec2 anchor = -d * 0.5 * (abs(d.x) * aspect + abs(d.y));
    p -= d * dot(p - anchor, d) * s / (1.0 + s);

    float blur  = 0.5 * maxBlur * c;
    float smear = 0.04 * s;

    if (blur + smear < 1e-4) {
        outputColor = vec4(sampleScene(p), 1.0);
        return;
    }

    const int TAPS = 24;
    vec3 col = vec3(0.0);
    float total = 0.0;
    for (int i = 0; i < TAPS; ++i) {
        float f = (float(i) + 0.5) / float(TAPS);
        float a = float(i) * 2.39996323; // Golden angle
        vec2 disc = sqrt(f) * blur * vec2(cos(a), sin(a));
        float w = 1.0 - 0.5 * f;
        col += sampleScene(p + disc - d * smear * fract(float(i) * 0.618034)) * w;
        total += w;
    }

    outputColor = vec4(col / total, 1.0);
}
