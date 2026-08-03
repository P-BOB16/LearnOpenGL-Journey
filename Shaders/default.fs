#version 330 core

out vec4 FragColor;

in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float change;
vec2 flip = vec2(-1.0f, 1.0f);

void main()
{
	FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord*flip), change);
}