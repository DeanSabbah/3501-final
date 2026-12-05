#version 330

// base vertex shader for lighting code

// Set automatically by openFrameworks' programmable renderer from the current
// matrix stack (camera begin() + any ofPushMatrix/ofMultMatrix/ofNode::draw).
// Do NOT set these manually - OF overwrites them on every matrix change.
uniform mat4 modelMatrix;               // object -> world
uniform mat4 modelViewProjectionMatrix; // object -> clip

// Attribute locations bound by ofShader::bindDefaults():
// position = 0, color = 1, normal = 2, texcoord = 3
in vec4 position;
in vec4 color;
in vec3 normal;
in vec2 texcoord;

out vec2 Texcoord;
out vec3 FragPos;
out vec3 Normal;

void main() {
    Texcoord = texcoord;
    FragPos = (modelMatrix * position).xyz; // position in world space
    // Normal matrix keeps normals perpendicular even under non-uniform scale
    Normal = mat3(transpose(inverse(modelMatrix))) * normal; // normals in world space
    gl_Position = modelViewProjectionMatrix * position;
}
