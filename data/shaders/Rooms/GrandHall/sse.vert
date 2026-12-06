#version 330

uniform mat4 modelViewProjectionMatrix;

uniform mat4  cameraViewProjection;
uniform vec3  silhouettePos;
uniform vec3  cameraPos;
uniform float maxDistance;
uniform float aspect;

in vec4 position;
in vec2 texcoord;

out vec2 uv;
flat out vec2  stretchDir;  // unit direction toward the silhouette, aspect-corrected, y down to match uv
flat out float closeness;   // 0 = at maxDistance or further, 1 = touching
flat out float offCentre;   // 0 = silhouette dead ahead, 1 = off to the side (or behind)

void main() {
    uv = texcoord;

    float dist = distance(silhouettePos.xz, cameraPos.xz);
    closeness = 1.0 - smoothstep(0.0, maxDistance, dist);

    vec4 clip = cameraViewProjection * vec4(silhouettePos, 1.0);

    vec2 dir = vec2(clip.x * aspect, -clip.y);
    float len = length(dir);
    stretchDir = len > 1e-5 ? dir / len : vec2(0.0);

    // When it's straight ahead there is no sensible side to stretch toward (and the direction would
    // jitter), so the directional stretch fades out near the centre and only the zoom remains
    if (clip.w > 0.0) {
        vec2 ndc = clip.xy / clip.w;
        offCentre = clamp(length(vec2(ndc.x * aspect, ndc.y)) / 0.5, 0.0, 1.0);
    } else {
        offCentre = 1.0;
    }

    gl_Position = modelViewProjectionMatrix * position;
}
