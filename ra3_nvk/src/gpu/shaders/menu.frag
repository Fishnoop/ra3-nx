#version 460
// Das Einstellungsmenü (ra3_menue.cpp) über dem fertigen Bild: vormultipliziertes Alpha, gemischt mit ONE, 1 - A.
layout(binding = 0) uniform sampler2D menu;
layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 color;
void main() { color = texture(menu, uv); }
