#version 330 core
    layout (location = 0) in vec3 vPos;
	layout (location = 1) in vec3 vCol;
	layout (location = 2) in vec2 vUV;
	out vec2 vertuv;
    void main()
    {
       gl_Position = vec4(vPos.x, vPos.y, vPos.z, 1.0);
	   vertuv = vUV;
    }