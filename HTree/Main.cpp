#include "wtaPoint.hpp"

constexpr auto MARGIN(20l);
constexpr auto DEPTH(6u);

void DrawHFractal(HDC hdc, const wta::iPoint_t& center, LONG size, UINT depth)
{
	if(!depth)
	{
		return;
	}

	const auto half(size / 2l);
	const wta::iPoint_t left(center.getx() - half, center.gety());
	const wta::iPoint_t right(center.getx() + half, center.gety());
	const auto topLeft(center - half);
	const wta::iPoint_t bottomLeft(center.getx() - half, center.gety() + half);
	const wta::iPoint_t topRight(center.getx() + half, center.gety() - half);
	const auto bottomRight(center + half);

	MoveToEx(hdc, left.getx(), left.gety(), nullptr);
	LineTo(hdc, right.getx(), right.gety());
	MoveToEx(hdc, topLeft.getx(), topLeft.gety(), nullptr);
	LineTo(hdc, bottomLeft.getx(), bottomLeft.gety());
	MoveToEx(hdc, topRight.getx(), topRight.gety(), nullptr);
	LineTo(hdc, bottomRight.getx(), bottomRight.gety());

	DrawHFractal(hdc, topLeft, half, depth - 1);
	DrawHFractal(hdc, bottomLeft, half, depth - 1);
	DrawHFractal(hdc, topRight, half, depth - 1);
	DrawHFractal(hdc, bottomRight, half, depth - 1);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		const wta::iPoint_t LeftTop(rc.left, rc.top);
		const wta::iPoint_t RightBottom(rc.right, rc.bottom);
		const auto dimensions(RightBottom - LeftTop);
		const auto available(dimensions - 2 * MARGIN);
		const auto size(available.min());
		const auto dimHalf(dimensions / 2);
		const wta::iPoint_t center(rc.left + dimHalf.getx(), rc.top + dimHalf.gety());

		auto brush(static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
		FillRect(hdc, &rc, brush);

		auto pen(CreatePen(PS_SOLID, 1, wta::WHITE));
		auto oldPen(SelectObject(hdc, pen));

		DrawHFractal(hdc, center, size, DEPTH);
		SelectObject(hdc, oldPen);
		DeleteObject(pen);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		return DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"HFractalClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"H-Fractal", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}
