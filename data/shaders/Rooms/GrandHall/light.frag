#version 330

in vec3 FragPos;
in vec3 Normal;
in vec2 Texcoord;

uniform sampler2D tex0;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform int useTexture;
uniform float lightStrength;

out vec4 fragColor;

void main() {
    float ambient = lightStrength / 250.0; // LightStrength will probably be 10 when it's on

    vec3 baseColor = useTexture != 0 ? texture(tex0, Texcoord).rgb : objectColor;

    const vec3 spotDir = vec3(0.0, -1.0, 0.0);
    float radius = 0.5 * lightStrength;
    float cosOuter = cos(atan(radius, max(lightPos.y, 1e-3)));
    float cosInner = mix(cosOuter, 1.0, 0.15);

    vec3 toFrag = FragPos - lightPos;
    vec3 L = normalize(-toFrag);
    float theta = dot(normalize(toFrag), spotDir);
    float cone = lightStrength > 0.0 ? smoothstep(cosOuter, cosInner, theta) : 0.0;

    vec3 N = normalize(Normal);
    if (dot(N, viewPos - FragPos) < 0.0) N = -N;

    float diffuse = max(dot(N, L), 0.0);

    vec3 V = normalize(viewPos - FragPos);
    vec3 H = normalize(L + V);
    float specular = diffuse > 0.0 ? 0.5 * pow(max(dot(N, H), 0.0), 64.0) : 0.0;

    const float brightness = 2.5;
    float spot = cone * brightness * (diffuse + specular);

    // Make top of room fade to black
    const float fadeStart = 6.0, fadeEnd = 10.0;
    float darken = 1.0 - smoothstep(fadeStart, fadeEnd, FragPos.y);

    vec3 result = (ambient + spot) * baseColor * lightColor * darken;
    fragColor = vec4(result, 1.0);
}
