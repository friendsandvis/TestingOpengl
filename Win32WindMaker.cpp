#include"Win32WindMaker.h"
#include <codecvt>
//note that glad has been used to create code header for wgl 1 but loading is done manyually as found no straight way to init glad for gl and wgl at same time with its own loader.
#include<glad/glad_wgl.h>
#define USEMORDERNCONTEXTCREATION
//not using glad loader so define the used wgl function pointers from glad header
PFNWGLCREATECONTEXTATTRIBSARBPROC glad_wglCreateContextAttribsARB =NULL;
PFNWGLCHOOSEPIXELFORMATARBPROC glad_wglChoosePixelFormatARB =NULL;
Win32WindMaker::Win32WindMaker()
	:m_windowDC(NULL),
	m_BasicContext(NULL),
	m_hwnd(NULL),
	m_Context(NULL)
{

}
Win32WindMaker::~Win32WindMaker()
{
	if (m_Context != NULL)
	{
		wglMakeCurrent(m_windowDC, NULL);
		wglDeleteContext(m_Context);
		if (m_hwnd != NULL)
		{
			DestroyWindow(m_hwnd);
		}
	}
}
void Win32WindMaker::CreateWind(unsigned width, unsigned height, std::string windowname)
{
	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
	std::wstring windowName_wstr = converter.from_bytes(windowname.c_str());
	m_width = width;
	m_height = height;
	wchar_t CLASS_NAME[] = L" Window Class";
	WNDCLASS wndclass = { 0 };
	wndclass.hInstance = GetModuleHandle(nullptr);
	wndclass.lpszClassName = CLASS_NAME;
	wndclass.lpfnWndProc = ProcManager::WindowProc;
	wndclass.style = CS_OWNDC;
	ATOM atomres = RegisterClass(&wndclass);
	assert(atomres != 0);
	m_hwnd =
		CreateWindowEx(0, CLASS_NAME, windowName_wstr.c_str(), WS_OVERLAPPEDWINDOW, 0, 0, width, height, NULL, NULL, wndclass.hInstance, NULL);
	assert(m_hwnd != NULL);
	ShowWindow(m_hwnd, SW_SHOW);
	RECT clientRect = {0};
	GetClientRect(m_hwnd, &clientRect);
	m_renderableWidth = static_cast<unsigned int>(clientRect.right - clientRect.left);
	m_renderableHeight = static_cast<unsigned int>(clientRect.bottom - clientRect.top);

}
void Win32WindMaker::RunLoop(Renderable* openglManager)
{
	ProcManager::openglManager = openglManager;


	//using hwnd here instead of null causes window created to be in stuck state
	MSG msg = { 0 };
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				bool requestquit = true;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	







}
void Win32WindMaker::CreateBasicContext()
{
	m_windowDC = GetDC(m_hwnd);
	assert(m_windowDC != NULL);
	PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,    // Flags
		PFD_TYPE_RGBA,        // The kind of framebuffer. RGBA or palette.
		32,                   // Colordepth of the framebuffer.
		0, 0, 0, 0, 0, 0,
		0,
		0,
		0,
		0, 0, 0, 0,
		24,                   // Number of bits for the depthbuffer
		8,                    // Number of bits for the stencilbuffer
		0,                    // Number of Aux buffers in the framebuffer.
		PFD_MAIN_PLANE,
		0,
		0, 0, 0
	};
	int pixelFormat = ChoosePixelFormat(m_windowDC,&pfd);
	assert(pixelFormat != 0);
	SetPixelFormat(m_windowDC, pixelFormat, &pfd);
	m_BasicContext = wglCreateContext(m_windowDC);
	assert(m_BasicContext != NULL);
	m_Context = m_BasicContext;

}
void Win32WindMaker::MakeContextCurrent()
{
	BOOL res=wglMakeCurrent(m_windowDC, m_Context);
	assert(res);
}
void Win32WindMaker::CreateFinalContext()
{
	CreateBasicContext();
	//since we created basic context right bsfore so set basic context to current
	MakeContextCurrent();
#ifdef USEMORDERNCONTEXTCREATION
	LoadWGLFunctions();
	//remove current context as functions have been loaded(we are not using any opengl specific function to load wgl as we are not quering for there availability is basic content even needed in this case?Maybe as a fallback its ok
	wglMakeCurrent(m_windowDC, NULL);
	const int pixelFormatattrib[] =
	{
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		0, // End
	};
	int pixelFormat;
	unsigned int retrivedFormatCount;
	wglChoosePixelFormatARB(m_windowDC, pixelFormatattrib, NULL, 1, &pixelFormat, &retrivedFormatCount);
	const int contextAttribs[] = 
	{
	WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
	WGL_CONTEXT_MINOR_VERSION_ARB, 3,
	WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
	WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
	0
	};
	m_Context = wglCreateContextAttribsARB(m_windowDC, NULL, contextAttribs);
	assert(m_Context != NULL);
#endif // USEMORDERNCONTEXTCREATION
}
void* Win32WindMaker::GetGLFunctionPtr(const char* funcName)
{
	void* Fptr=static_cast<void*>(wglGetProcAddress(funcName));
	//opengl function loading failure can return any 0,1,2,3,-1 so check for any
	if (Fptr == 0 ||
		Fptr == (void*) 1 ||
		Fptr == (void*) 2 ||
		Fptr == (void*) 3 ||
		Fptr == (void*) -1)
	{
		//try loading from dll
		HMODULE openglModule = LoadLibraryA("opengl32.dll");
		if(openglModule != NULL)
		{
		Fptr = (void*)GetProcAddress(openglModule, funcName);
		}
	
	}
	return Fptr;
}
void Win32WindMaker::SwapBuffers()
{
	WIN32::SwapBuffers(m_windowDC);
}
void Win32WindMaker::LoadWGLFunctions()
{
	//get procs to use mordern opengl context creation
	glad_wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)GetGLFunctionPtr("wglChoosePixelFormatARB");
	glad_wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)GetGLFunctionPtr("wglCreateContextAttribsARB");
}