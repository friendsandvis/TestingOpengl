#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<assert.h>
#define WINWIDTH 1920
#define WINHEIGHT 1080
int main()
{
	//windowing
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* glfwWindow = glfwCreateWindow(WINWIDTH, WINHEIGHT, "testingOpengl", NULL, NULL);
	assert(glfwWindow != nullptr);
	glfwMakeContextCurrent(glfwWindow);
	//glad init
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	//opengl usage simple
	{
		glViewport(0, 0, WINWIDTH, WINHEIGHT);
	}

	//renderloop
	while (!glfwWindowShouldClose(glfwWindow))
	{
		// input
		//render
		glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glfwSwapBuffers(glfwWindow);
		glfwPollEvents();
	}
	//windowing terminate
	glfwTerminate();
	return 0;
}