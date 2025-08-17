#include"Win32WindMaker.h"
#include <codecvt>

Win32WindMaker::Win32WindMaker()
{

}
Win32WindMaker::~Win32WindMaker()
{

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
		CreateWindowEx(0, CLASS_NAME, windowName_wstr.c_str(), WS_OVERLAPPEDWINDOW, 0, 0, m_width, m_height, NULL, NULL, wndclass.hInstance, NULL);
	assert(m_hwnd != NULL);
	ShowWindow(m_hwnd, SW_SHOW);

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
	m_BasicContext = wglCreateContext(m_windowDC);

}
void Win32WindMaker::MakeBasicContextCurrent()
{
	BOOL res=wglMakeCurrent(m_windowDC, m_BasicContext);
	assert(res);
}
