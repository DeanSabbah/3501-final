#version 330

in vec2 uv;
uniform sampler2D tex0;

out vec4 outputColor;

void main()
{
        float Pixels = 2048.0;
        float dx = 4.5 * (1.3 / Pixels);
        float dy = 8.0 * (1.3 / Pixels);
        vec2 Coord = vec2(dx * floor(uv.x / dx), dy * floor(uv.y / dy));
        outputColor = texture(tex0, Coord);
}