#version 330 core
    layout (location = 0) in vec3 vPos;
	layout (location = 1) in vec3 vCol;
	layout (location = 2) in vec2 vUV;
	uniform mat4 projMat;
	uniform mat4 viewMat;
	uniform mat4 modelMat;
	out vec2 vertuv;
	out vec3 Vpos;
	
    void main()
    {
       gl_Position = (projMat * viewMat * modelMat) * vec4(vPos.x, vPos.y, vPos.z, 1.0);
	   vertuv = vUV;
	   Vpos = vPos.xyz;
    }