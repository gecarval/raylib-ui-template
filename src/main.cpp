#include "Button.hpp"
#include "Camera2D.hpp"
#include "Checkbox.hpp"
#include "Color.hpp"
#include "ContextMenu.hpp"
#include "Dropdown.hpp"
#include "FlexBox.hpp"
#include "Focus.hpp"
#include "Label.hpp"
#include "Slider.hpp"
#include "TabBar.hpp"
#include "Vector2.hpp"
#include "Window.hpp"

#include <array>
#include <cstddef>
#include <string>
#include <vector>

constexpr int  windowWidth = 1280;
constexpr int  windowHeight = 720;
constexpr int  targetFps = 60;
constexpr char windowTitle[] = "raylib + UI";

constexpr float minZoom = 0.1f;
constexpr float maxZoom = 10.0f;
constexpr float gridStep = 50.0f;
constexpr int	gridLines = 40;

const std::vector<std::string> colorNames = {"Sky", "Lime", "Gold", "Pink"};
constexpr std::array<raylib::Color, 4> colors = {SKYBLUE, LIME, GOLD, PINK};

// Everything the panel edits. Widgets read and write it through callbacks.
struct Scene {
	float		radius = 80.0f;
	float		spinSpeed = 45.0f; // degrees per second
	float		angle = 0.0f;
	std::size_t colorIndex = 0;
	bool		showGrid = true;
	bool		paused = false;
};

// Owns the widgets. Callbacks capture `this`, so it is never copied or moved.
class Interface {
  private:
	Scene					&_scene;
	Focus					 _focus;
	FlexBox					 _panel;
	ContextMenu				 _menu;
	std::array<FlexBox *, 2> _pages;

	// A page is a FlexBox with an empty title: an invisible group that the
	// panel lays out like any other widget.
	void showPage(std::size_t index) {
		for (std::size_t i = 0; i < _pages.size(); i++)
			_pages[i]->setVisible(i == index);
		_panel.layout();
	}

	void buildShapePage(FlexBox &page) {
		page.add<Slider>(
			"Radius", 10, 300, 1, [this] { return _scene.radius; },
			[this](float value) { _scene.radius = value; });
		page.add<Dropdown>(
			"Colour", colorNames, [this] { return _scene.colorIndex; },
			[this](std::size_t index) { _scene.colorIndex = index; });
		page.add<Slider>(
			"Spin speed", -360, 360, 5, [this] { return _scene.spinSpeed; },
			[this](float value) { _scene.spinSpeed = value; });
	}

	void buildViewPage(FlexBox &page) {
		page.add<Label>("Drag outside the panel to pan, scroll to zoom, "
						"right-click for the menu.");
		page.add<Label>(
			[this] { return TextFormat("Angle: %.0f degrees", _scene.angle); },
			240.0f);
		page.add<Checkbox>(
			"Show grid", [this] { return _scene.showGrid; },
			[this](bool value) { _scene.showGrid = value; });
		page.add<Checkbox>(
			"Pause", [this] { return _scene.paused; },
			[this](bool value) { _scene.paused = value; });
		page.add<Button>("Reset scene", [this] { _scene = Scene(); });
	}

  public:
	explicit Interface(Scene &scene)
		: _scene(scene), _panel("Settings", raylib::Vector2(10, 10)) {
		_panel.add<TabBar>(std::vector<std::string>{"Shape", "View"},
						   [this](std::size_t index) { showPage(index); });
		_pages[0] = &_panel.add<FlexBox>("", raylib::Vector2(),
										 FlexBox::Direction::Column, 0.0f);
		_pages[1] = &_panel.add<FlexBox>("", raylib::Vector2(),
										 FlexBox::Direction::Column, 0.0f);
		buildShapePage(*_pages[0]);
		buildViewPage(*_pages[1]);
		showPage(0);

		_menu.addItem("Show / hide settings",
					  [this] { _panel.setVisible(!_panel.isVisible()); });
		_menu.addItem("Reset scene", [this] { _scene = Scene(); });
	}
	Interface(const Interface &) = delete;
	Interface &operator=(const Interface &) = delete;

	// Returns true when the UI used the mouse, so the game should ignore it.
	bool update() {
		const raylib::Vector2 mouse = GetMousePosition();
		// The menu goes first: when open it takes clicks before the panel.
		bool mouseOverUI = _menu.update(mouse, _focus);
		if (!mouseOverUI) mouseOverUI = _panel.update(mouse, _focus);
		if (!mouseOverUI && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
			_menu.open(mouse);
		return mouseOverUI;
	}

	// True while a slider value is being typed: keys belong to the UI.
	bool isTyping() const {
		return _focus.isKeyboardCaptured();
	}

	void draw() const {
		_panel.draw();
		_panel.drawOverlay();
		_menu.draw();
	}
};

// Left drag pans, the wheel zooms around the cursor.
static void updateCamera(raylib::Camera2D &camera, bool mouseOverUI) {
	camera.offset =
		raylib::Vector2(GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f);
	if (mouseOverUI) return;
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
		const raylib::Vector2 delta =
			raylib::Vector2(GetMouseDelta()) / camera.zoom;
		camera.target = raylib::Vector2(camera.target) - delta;
	}
	const float wheel = GetMouseWheelMove();
	if (wheel == 0.0f) return;
	const raylib::Vector2 mouse = GetMousePosition();
	const raylib::Vector2 before = camera.GetScreenToWorld(mouse);
	camera.zoom = Clamp(camera.zoom * (1.0f + wheel * 0.1f), minZoom, maxZoom);
	const raylib::Vector2 after = camera.GetScreenToWorld(mouse);
	camera.target = raylib::Vector2(camera.target) + (before - after);
}

static void drawGrid() {
	constexpr float extent = gridStep * gridLines / 2.0f;
	for (int i = 0; i <= gridLines; i++) {
		const float			at = -extent + i * gridStep;
		const raylib::Color color = (i == gridLines / 2) ? GRAY : DARKGRAY;
		DrawLineV(raylib::Vector2(at, -extent), raylib::Vector2(at, extent),
				  color);
		DrawLineV(raylib::Vector2(-extent, at), raylib::Vector2(extent, at),
				  color);
	}
}

static void drawScene(const Scene &scene) {
	if (scene.showGrid) drawGrid();
	const raylib::Color color = colors[scene.colorIndex];
	DrawPoly(raylib::Vector2(0, 0), 6, scene.radius, scene.angle, color);
	DrawPolyLinesEx(raylib::Vector2(0, 0), 6, scene.radius + 6, scene.angle,
					3.0f, color.Fade(0.5f));
}

int main(void) {
	raylib::Window window(windowWidth, windowHeight, windowTitle,
						  FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
	window.SetTargetFPS(targetFps);
	SetExitKey(KEY_NULL); // Esc cancels typing in a slider instead

	Scene			 scene;
	Interface		 interface(scene);
	raylib::Camera2D camera{raylib::Vector2(), raylib::Vector2()};

	while (!window.ShouldClose()) {
		const bool mouseOverUI = interface.update();
		updateCamera(camera, mouseOverUI);
		if (!scene.paused) scene.angle += scene.spinSpeed * GetFrameTime();

		window.BeginDrawing().ClearBackground(raylib::Color(24, 24, 30, 255));
		camera.BeginMode();
		drawScene(scene);
		camera.EndMode();
		interface.draw();
		DrawFPS(GetScreenWidth() - 90, 10);
		window.EndDrawing();
	}
	return 0;
}
