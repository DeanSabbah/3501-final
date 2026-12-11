#version 330

uniform sampler2D tex0;

uniform vec2  windowUV; // Vanishing point (uv space, y down)
uniform float aspect;
uniform float strength;
uniform float progress; // 0 at the door, 1 at the window

in vec2 uv;
out vec4 outputColor;

const float BACK_WALL = 0.35; // Box radius of the back wall in the unstretched image
const int   TAPS = 12;
const float SMEAR = 0.12;
const float FOG = 0.25;

vec2 toScreen(vec2 t) { return (t - 0.5) * vec2(aspect, 1.0); }
vec2 toUV(vec2 p)     { return p / vec2(aspect, 1.0) + 0.5; }

void main() {
    if (strength < 1e-4) {
        outputColor = vec4(texture(tex0, uv).rgb, 1.0);
        return;
    }

    vec2 h = vec2(0.5 * aspect, 0.5);
    vec2 c = clamp(toScreen(windowUV), -0.98 * h, 0.98 * h);
    vec2 d = toScreen(uv) - c;

    // Rectangular radius around c: 0 at c, 1 on the screen border
    vec2 ext = max(h - sign(d) * c, 1e-3);
    float rn = max(max(abs(d.x) / ext.x, abs(d.y) / ext.y), 1e-5);

    // Corridor model: radius r sits at depth 1/r, and depths past the screen edge are scaled by S
    float S = 1.0 + strength;
    float backOut = 1.0 / (1.0 + (1.0 / BACK_WALL - 1.0) * S);

    float rs, addedDepth;
    if (rn >= backOut) {
        rs = 1.0 / (1.0 + (1.0 / rn - 1.0) / S);
        addedDepth = 1.0 / rn - 1.0 / rs;
    } else {
        rs = rn * BACK_WALL / backOut;
        addedDepth = 1.0 / backOut - 1.0 / BACK_WALL;
    }

    vec2 src = c + d * (rs / rn);
    vec2 smear = d * SMEAR * (1.0 - 1.0 / S) * smoothstep(backOut, 1.0, rn);

    vec3 col = vec3(0.0);
    for (int i = 0; i < TAPS; ++i)
        col += texture(tex0, clamp(toUV(src - smear * float(i) / float(TAPS - 1)), 0.0, 1.0)).rgb;
    col /= float(TAPS);

    float fog = 1.0 - exp(-FOG * addedDepth);
    outputColor = vec4(col * (1.0 - 0.8 * fog * (1.0 - 0.5 * progress)), 1.0);
}
