#version 330

in vec3 FragPos;
in vec3 Normal;
in vec2 Texcoord;

uniform float t;
uniform float lightRadius;
uniform sampler2D tex0;
uniform vec3 lightPos;
uniform vec3 ceilingLightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 ceilingLightColor;
uniform vec3 objectColor;
uniform mat4 roomInverse; // World -> room-local
uniform vec3 roomSize;    // (width, height, length) in room-local space

out vec4 fragColor;

void main()
{

    // Ambient
    float ambient = 0.5;

    // Diffuse - Lantern
    vec3 N = normalize(Normal); // interpolation might give something that isn't unit length
    // Two-sided lighting: walls and doors are single quads, so light whichever side faces the camera
    if (dot(N, viewPos - FragPos) < 0.0) N = -N;
    vec3 L = normalize(lightPos - FragPos);
    float diffuse = max(dot(N, L), 0.0);
    // diffuse = 0; // option for testing

    // Specular - Lantern
    float specularStrength = 0.5;
    vec3 V = normalize(viewPos - FragPos);
    // vec3 R = normalize(-L + 2.0*N*dot(L,N));
    // float spec = pow(max(dot(V, R), 0.0), 8);
    vec3 H = normalize(L + V);
    float spec = (dot(N, L) > 0.0) ? pow(max(dot(N, H), 0.0), 64.0) : 0.0;
    float specular = specularStrength * spec;
	//specular = 0; // option for testins


    // Diffuse - Ceiling
    if (dot(N, viewPos - FragPos) < 0.0) N = -N;
    L = normalize(ceilingLightPos - FragPos);
    float diffuseC = max(dot(N, L), 0.0);
    // diffuse = 0; // option for testing

    // Specular - Ceiling
    specularStrength = 0.8;
    // vec3 R = normalize(-L + 2.0*N*dot(L,N));
    // float spec = pow(max(dot(V, R), 0.0), 8);
    H = normalize(L + V);
    spec = (dot(N, L) > 0.0) ? pow(max(dot(N, H), 0.0), 64.0) : 0.0;
    float specularC = specularStrength * spec;
	//specular = 0; // option for testins


    vec4 tex_result = texture(tex0, Texcoord);
    if (tex_result.r < 0.001 && tex_result.g < 0.001 && tex_result.b < 0.001) {
        // NOTE: Ensure default object color is black so that the light shader doesn't apply any color to the object when the texture is black
        tex_result.rgb = objectColor; // Use object colour if there's no texture
    }

    float dist = length(lightPos - FragPos);
    float flicker = sin(t*15) * cos(t*33) * 0.025; // Adds fire flicker effect
    float atten = clamp(1.0 - dist / lightRadius, 0.0, 1.0);
    atten = atten * atten;
    
    // Only illuminate interior
    vec3 probe = (roomInverse * vec4(FragPos + N * 0.05, 1.0)).xyz;
    bool facesInside = all(greaterThanEqual(probe, vec3(0.0))) && all(lessThanEqual(probe, roomSize));

    vec3 result;
    if (facesInside)
        result = (ambient + (diffuse + specular + flicker) * atten/2 + (1.2 * diffuseC + specularC) * atten * 2) * tex_result.rgb * lightColor * ceilingLightColor;
    else
        result = (diffuse + specular + flicker) * atten * tex_result.rgb * lightColor; // Same as Rooms/Hallway/light.frag
    fragColor = vec4(result.rgb, 1.0);
    // fragColor = vec4(vec3(atten), 1.0); // Option for testing light attenuation
    // fragColor = vec4(vec3(length(Normal)), 1.0); // Check normal length
    // fragColor = vec4(normalize(Normal) * 0.5 + 0.5, 1.0); // Check normal direction
    // fragColor = vec4(vec3(spec) * atten, 1.0);
    /*
    // test to show visualization of surface normals 
    if (FragPos.x > 0) fragColor = vec4(1,0,0,1);
    fragColor.rgb = vec3(N.x*0.5+0.5, 0.3, N.z*0.5+0.5);
    */
    // fragColor = vec4(0.7,0.3,0.1,1.0); // test with constant color
}

