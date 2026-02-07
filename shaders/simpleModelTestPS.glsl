#version 330 core
out vec4 FragColor;
in vec2 vertuv;
in vec3 Vpos;
void main()
{
	FragColor = vec4(Vpos.xyz,1.0f);//vec4(1.0f,0.0f,1.0f,1.0f);
}