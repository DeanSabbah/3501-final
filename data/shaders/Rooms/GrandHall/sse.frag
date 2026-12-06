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
vec2 toUV(vec2 p)     { return p / vec2(aspect, 1.0) + 0.5; }

void main() {
    float c = closeness * closeness;

    vec2 p = toScreen(uv);

    float zoom = 1.0 + maxZoom * c + 0.03 * c * sin(time * 6.0);
    p /= zoom;

    float s = maxStretch * c * offCentre;
    vec2 d = stretchDir; // Stretch towards silhouette
    float halfExtent = 0.5 * (abs(d.x) * aspect + abs(d.y)); // distance from centre to the edge along d
    vec2 anchor = -d * halfExtent;

    float along = dot(p - anchor, d);
    float squash = 1.0 - 1.0 / (1.0 + s);
    p -= d * along * squash;

    float blur  = maxBlur * c / 2;
    float smear = 0.04 * s;

    if (blur + smear < 1e-4) { // Far away: nothing to blur, skip the extra samples
        outputColor = vec4(texture(tex0, clamp(toUV(p), 0.0, 1.0)).rgb, 1.0);
        return;
    }

    const int TAPS = 24;
    const float GOLDEN_ANGLE = 2.39996323;
    vec3 col = vec3(0.0);
    float total = 0.0;
    for (int i = 0; i < TAPS; ++i) {
        float f = (float(i) + 0.5) / float(TAPS);
        float r = sqrt(f) * blur;
        float a = float(i) * GOLDEN_ANGLE;
        vec2 disc = r * vec2(cos(a), sin(a));
        float k = fract(float(i) * 0.618034);

        vec2 q = p + disc - d * smear * k;
        float w = 1.0 - 0.5 * f;
        col += texture(tex0, clamp(toUV(q), 0.0, 1.0)).rgb * w;
        total += w;
    }

    outputColor = vec4(col / total, 1.0);
}
