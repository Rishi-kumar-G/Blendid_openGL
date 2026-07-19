#version 330 core
out vec4 FragColor;
in vec4 point_color;
void main()
{
	FragColor = point_color;
}