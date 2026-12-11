#version 330

in vec2 uv;
uniform sampler2D tex0;

out vec4 outputColor;

void main()
{
        float Pixels = 4096.0 * 1.5;
        float dx = 9.0 * (1.0 / Pixels);
        float dy = 16.0 * (1.0 / Pixels);
        vec2 Coord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy));
        outputColor = texture(tex0, Coord);
}