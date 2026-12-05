#version 330

in vec3 FragPos;
in vec3 Normal;
in vec2 Texcoord;

uniform float t;
uniform sampler2D tex0;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform int useTexture; // 0 = untextured mesh (use objectColor), 1 = sample tex0

out vec4 fragColor;

void main()
{

    // Ambient
    float ambient = 0.1;

    // Diffuse
    vec3 N = normalize(Normal); // interpolation might give something that isn't unit length
    // Two-sided lighting: walls and doors are single quads, so light whichever side faces the camera
    if (dot(N, viewPos - FragPos) < 0.0) N = -N;
    vec3 L = normalize(lightPos - FragPos);
    float diffuse = max(dot(N, L), 0.0);
    // diffuse = 0; // option for testing


    // Don't sample tex0 for untextured meshes: OF never unbinds GL textures, so whatever was
    // bound last (e.g. the bitmap font atlas after drawing text) would leak into the colour
    vec3 baseColor = (useTexture != 0) ? texture(tex0, Texcoord).rgb : objectColor;

    vec3 V = normalize(viewPos - FragPos);
    float flicker = sin(t*21) * cos(t*35) * 0.025; // Adds fire flicker effect
    float boost = ambient * max(dot(N, V), 0.0) + flicker * 0.1; // Boost light for arm based on angle to camera and flicker
    
    vec3 result = (ambient + boost + diffuse) * baseColor * lightColor;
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

