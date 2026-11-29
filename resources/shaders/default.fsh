#version 330 core

in vec4 vcolor;
in vec2 vuv;

uniform sampler2D tex;
uniform bool use_tex;

out vec4 FragColor;

void main() {
    FragColor = vcolor;

    if (use_tex) FragColor *= texture(tex, vuv);
}
