/**************************************************************
*                      Программирование                       *
* ----------------------------------------------------------  *
* Project Type: Win64 Console Application                     *
* Project Name: OOP_LAB1_LE                                   *
* File Name: IDK.h					                          *
* Programmers:Шеин Д.К., Бригада 4, Группа 209Б               *
* Modified -                                                  *
* Created: 23.03.25                                           *
* Last Revision: 12.04.24                                     *
* Comment: Объявление классов						          *
***************************************************************/

#pragma once

/**********************************************************
*					ОБЪЯВЛЕНИЕ КЛАССОВ					  *
**********************************************************/

// Интерфейс Фредди

class IFreddy {
protected:
	virtual void core(int x0, int y0, COLORREF clr) = 0;
	virtual void head(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) = 0;
	virtual void arm(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) = 0;
	virtual void body(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) = 0;
	virtual void leg(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) = 0;

};

// Класс описывающий пару координат х и у
class Location {
protected:		// модификатор доступа для прямого использования потомками
	int x, y;

public:
	Location(int new_x, int new_y);
	~Location();
	int  getX();
	void setX(int new_x);
	int  getY();
	void setY(int new_y);
};

// Абстрактный класс, описывающий препятствие на экране
class ABC_Object : public Location {
protected:
	int id;
	// Препятствия будут вписаны в прямоугольник с длиной size_x и шириной size_y
	int size_x;
	int size_y;
	bool visible;
	double scale;

public:
	ABC_Object(int new_x, int new_y, double new_scale);
	~ABC_Object();
	int getID();
	void setID(int new_id);
	int  getsizeX();
	void setsizeX(int new_szX);
	int  getsizeY();
	void setsizeY(int new_szY);
	bool isVisible();
	void setVisible(bool v);
	// Чистая вирутальная функция для отрисовки препятствия
	virtual void Show() = 0;
	// Чистая вирутальная функция для сокрытия препятствия
	virtual void Hide() = 0;
};

// Абстрактный базовый класс для поверхности
class Tile : public ABC_Object
{
private:
	int size = 0;
	bool visited; // Флаг посещения для генерации лабиринта
public:
	Tile(int x, int y);
	virtual ~Tile() = default;

	//Tile() : visited(false) {} // Инициализация в конструкторе

	// Виртуальные методы для работы с флагом посещения
	virtual bool IsVisited();
	virtual void SetVisited(bool isVisited);

	int GetSize();
	void SetSize(int new_size);

	virtual void Show() override = 0;
	virtual void Hide() = 0;
};

// Класс для стен лабиринта
class Wall : public Tile
{
public:
	Wall(int x, int y);
	~Wall() = default;

	virtual void Show() override;
	virtual void Hide();
};

// Класс для пола лабиринта
class Floor : public Tile
{
public:
	Floor(int x, int y);
	~Floor() = default;

	virtual void Show() override;
	virtual void Hide();
};

// Класс для выхода
class Exit : public Tile
{
public:
	Exit(int x, int y);
	~Exit() = default;

	virtual void Show() override;
	virtual void Hide();
};

// Класс для ловушек
class Trap : public Tile
{
public:
	Trap(int x, int y, bool visible = false);
	~Trap() = default;

	virtual void Show() override;
	virtual void Hide();
};

// Класс для сокровищ
class Treasure : public Tile
{
public:
	Treasure(int x, int y, bool visible = false);
	~Treasure() = default;

	virtual void Show() override;
	virtual void Hide();
};

// Класс, описывающий препятствие - флаг
class Head : public ABC_Object {
protected:
public:
	Head(int new_x, int new_y);
	~Head();
	// Переопределеные методы Hide и Show для флага
	virtual void Show();
	virtual void Hide();
};

class Arm : public ABC_Object {
protected:
public:
	Arm(int new_x, int new_y);
	~Arm();
	// Переопределеные методы Hide и Show для флага
	virtual void Show();
	virtual void Hide();
};

class Body : public ABC_Object {
protected:
public:
	Body(int new_x, int new_y);
	~Body();
	// Переопределеные методы Hide и Show для флага
	virtual void Show();
	virtual void Hide();
};

class Leg : public ABC_Object {
protected:
public:
	Leg(int new_x, int new_y);
	~Leg();
	// Переопределеные методы Hide и Show для флага
	virtual void Show();
	virtual void Hide();
};


class Endoskeleton : public ABC_Object, public IFreddy {
protected:
	int core_height;
	int core_width;
	int screenX;
	int currentLocation;
public:
	Endoskeleton(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Endoskeleton();
	int getlocation();

	void core(int x0, int y0, COLORREF clr);
	void head(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);
	void arm(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);
	void body(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);
	void leg(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);


	virtual void Show();
	virtual void Hide();

	void moveTo(int new_x, int new_y);
	bool drag(ABC_Object** parts, void (*LocationFunc[])(), int choice, int step);

	virtual bool hasCollisionWith(ABC_Object* obstacle);
	void checkLocationBounds(void (*LocationFunc[])(), int& currentLocation, int leftBound, int rightBound);
};

class Freddy16 : public Endoskeleton {
public:
	Freddy16(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy16();

	void head(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);

	virtual void Show();
	virtual void Hide();
};

class Freddy26 : public Freddy16 {
public:
	Freddy26(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy26();

	void body(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);

	virtual void Show();
	virtual void Hide();
};

class Freddy36 : public Freddy26 {
public:
	Freddy36(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy36();

	void leg(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);

	virtual void Show();
	virtual void Hide();
};

class Freddy46 : public Freddy36 {
public:
	Freddy46(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy46();

	virtual void Show();
	virtual void Hide();
};

class Freddy56 : public Freddy46 {
public:
	Freddy56(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy56();

	void arm(int x0, int y0, COLORREF border_clr, COLORREF fill_clr);

	virtual void Show();
	virtual void Hide();
};

class Freddy66 : public Freddy56 {
public:
	Freddy66(int new_x, int new_y, int cur_loc, double new_scale = 1.0);
	~Freddy66();

	virtual void Show();
	virtual void Hide();
};

// Класс для игрока
class Player : public ABC_Object
{
private:
	int health, mazeStep;
	ABC_Object* hero;
public:
	Player(int x, int y, int step);
	~Player() = default;

	int GetHealth();
	void SetHealth(int new_health);

	ABC_Object* getHero();
	void setHero(ABC_Object* new_hero);

	void Show() override;
	void Hide();

	void Move(int dx, int dy, Tile*** maze, int mazeWidth, int mazeHeight);
};

// Класс игры
class Game
{
private:
	Player* player;
	Tile*** maze;
	int mazeWidth, mazeHeight, tileSize;
	bool gameOver;
	bool win;

	Tile*** generateMaze();
	void generateMazeRecursive(int x, int y);

public:
	Game(int mazeWidth, int mazeHeight, int tileSize);
	~Game();

	void Show();
	void movePlayer(int dx, int dy);
	void restart();

	bool isGameOver(); 
	bool isWin();
};

// Вспомогательные функции
HDC GetConsoleDC();
void ReleaseConsoleDC(HDC hdc);
bool randomBool(double chance);