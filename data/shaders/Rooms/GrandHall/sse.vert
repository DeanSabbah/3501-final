#version 330

// Screen space effect for the Grand Hall: the view zooms in and stretches toward the silhouette
// as it closes in. Everything that only depends on per-frame uniforms is worked out here once per
// vertex and passed to the fragment shader flat, so the fragment shader only does the sampling.

// Set automatically by openFrameworks for the full-screen quad (screen-space ortho)
uniform mat4 modelViewProjectionMatrix;

// Set from C++ each frame
uniform mat4  cameraViewProjection; // player camera's world -> clip matrix (NOT the quad's)
uniform vec3  silhouettePos;        // silhouette world position
uniform vec3  cameraPos;            // player world position
uniform float maxDistance;          // distance at which the effect starts (0 effect beyond this)
uniform float aspect;               // screen width / height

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

    // clip.xy keeps the correct side even when the silhouette is behind the camera (w < 0), where
    // dividing by w would mirror it, so the direction is taken from clip.xy directly.
    // x is scaled by the aspect so the direction is correct on a non-square screen; y is flipped
    // because NDC y points up but uv y points down.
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
