#version 330

uniform sampler2D tex0;

uniform float aspect;
uniform float time;
uniform float maxZoom;
uniform float maxStretch;  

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

    const int SAMPLES = 8;
    float smear = 0.04 * s;
    vec3 col = vec3(0.0);
    float total = 0.0;
    for (int i = 0; i < SAMPLES; ++i) {
        float k = float(i) / float(SAMPLES - 1);
        float w = 1.0 - 0.7 * k;
        vec2 sampleUV = clamp(toUV(p - d * smear * k), 0.0, 1.0);
        col += texture(tex0, sampleUV).rgb * w;
        total += w;
    }

    outputColor = vec4(col / total, 1.0);
}
