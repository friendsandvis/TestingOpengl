#version 330 core
out vec4 FragColor;
in vec2 vertuv;
void main()
{
	FragColor = vec4(1.0f,0.0f,0.0f,1.0f);
    FragColor = vec4(vec3(vertuv.xy,0.0f), 1.0f);
}