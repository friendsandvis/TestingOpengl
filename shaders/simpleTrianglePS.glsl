#version 330 core
out vec4 FragColor;
in vec3 Vertcolour;
void main()
{
    FragColor = vec4(Vertcolour, 1.0f);
}