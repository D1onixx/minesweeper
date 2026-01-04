#pragma once

class block {
public:
	Rectangle properties = {0, 0, 30, 30};
	bool marked = false;
	bool opened = false;
	bool exploded = false;
	bool ready = false;
	int value;

	Texture2D texture_closed;
	Texture2D texture_opened;
	Texture2D texture_bomb_exploded;
	Texture2D texture_bomb_defused;
	Texture2D texture_marked;
	Texture2D texture_ready;
	
	Color number_color = {0, 0, 0, 0};

	void Open() {
		if (marked) return;
		opened = true;
		ready = false;
		DefineNumberColor();
		if (value == -1) exploded = true;
	}

	void DefineNumberColor() {
		if (value == 1) {
				number_color = {0, 0, 255, 255};}
		else if (value == 2) {
				number_color = {0, 180, 0, 255};}
		else if (value == 3) {
				number_color = {255, 0, 0, 255};}
		else if (value == 4) {
				number_color = {0, 18, 89, 255};}
		else if (value == 5) {
				number_color = {89, 0, 0, 255};}
		else if (value == 6) {
				number_color = {1, 131, 108, 255};}
		else if (value == 7) {
				number_color = {97, 133, 1, 255};}
		else if (value == 8) {
				number_color = {133, 1, 99, 255};}
	}
	void RestartTile() {
		number_color = {0, 0, 0, 0};
		opened = false;
		marked = false;
		exploded = false;
		ready = false;
		value = 0;
	}

	void _draw(Texture2D texture) {
		DrawTexturePro(texture, {0,0,64,64}, properties, {0, 0}, 0.0, WHITE);
	}
	void Draw() {
		if (ready) {
			_draw(texture_ready);
			return;
		}
		if (opened) {
			if (value == -1)
			{
				if (exploded) _draw(texture_bomb_exploded);
				else _draw(texture_bomb_defused);
			}
			else {
				_draw(texture_opened);
				DrawText(TextFormat("%i",value), properties.x + 10, properties.y + 7.5, 20, number_color);
			}
		}
		else {
			if (marked) _draw(texture_marked);
			else _draw(texture_closed);
		}
	}
};