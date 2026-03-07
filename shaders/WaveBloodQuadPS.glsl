#version 330 core
out vec4 FragColor;
in vec2 vertuv;
in vec3 Vpos;
uniform vec3 albedoCol;
void main()
{
	FragColor = vec4(albedoCol.xyz,1.0f);//vec4(1.0f,0.0f,0.0f,1.0f);
}