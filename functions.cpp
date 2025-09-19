#include <iostream>
#include <Windows.h>
#include <ctime>
#include <string>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include "parts.h"

#define KEY_DOWN(vk) (GetAsyncKeyState(vk) & 0x8000)
#define VK_R 0x52
using namespace std;

typedef void (*LocationFunc)();                     // для массива указателей на функции

HWND hWnd = FindWindowA("ConsoleWindowClass", NULL);
HDC hdc = GetDC(hWnd);

// Константы
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;
const int GLOBAL_Y_INDENT = 100;
const float GLOBAL_TRASURE_CHANCE = 0.1; // Диапазон - 0.0 - 1.0
const float GLOBAL_TRAP_CHANCE = 0.1; // Диапазон - 0.0 - 1.0
const COLORREF BACKGROUND_COLOR = RGB(45, 20, 50); // Темно-фиолетовый
const COLORREF BORDER_COLOR = RGB(0, 0, 0);        // Черный для границ
const COLORREF FILL_COLOR = RGB(139, 69, 19);      // Коричневый для заполнения

void ClearScreen() {
    HBRUSH hBrush = CreateSolidBrush(BACKGROUND_COLOR);
    SelectObject(hdc, hBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hBrush);
}

void DrawStage() {
    // 1. Заливаем все темным цветом (стены и потолок)
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50)); // Темный фиолетовый
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // 2. Рисуем пол ("сцена" и "зал")
    // Плитка пола в зале
    HBRUSH hFloorBrush = CreateSolidBrush(RGB(80, 40, 30)); // Темно-коричневый
    HPEN hFloorPen = CreatePen(PS_SOLID, 2, RGB(110, 60, 40)); // Чуть светлее для линий
    SelectObject(hdc, hFloorBrush);
    SelectObject(hdc, hFloorPen);

    // Основание пола (горизонтально, без сильной перспективы)
    int floorLevel = 700; // Уровень, на котором стоит игрок и аниматроники
    Rectangle(hdc, 0, floorLevel, 1920, 1080);

    // Разделительные линии плиток пола (горизонтальные)
    for (int i = 1; i < 10; i++) {
        MoveToEx(hdc, 0, floorLevel + i * 20, NULL);
        LineTo(hdc, 1920, floorLevel + i * 20);
    }
    // Вертикальные линии (слегка сходятся для легкой перспективы)
    for (int i = 0; i < 20; i++) {
        int x = i * 100;
        MoveToEx(hdc, x, floorLevel, NULL);
        LineTo(hdc, x + 200, 1080); // Линии уходят вниз под углом
    }
    DeleteObject(hFloorBrush);
    DeleteObject(hFloorPen);

    // 3. Рисуем СЦЕНУ (подиум)
    HBRUSH hStageBrush = CreateSolidBrush(RGB(120, 30, 30)); // Темно-красный
    HPEN hStagePen = CreatePen(PS_SOLID, 3, RGB(180, 50, 50));
    SelectObject(hdc, hStageBrush);
    SelectObject(hdc, hStagePen);

    int stageHeight = 100;
    int stageLevel = floorLevel - stageHeight; // Верх сцены
    int stageWidth = 600;
    int stageLeft = (1920 - stageWidth) / 2; // Сцена по центру экрана

    // Платформа сцены
    Rectangle(hdc, stageLeft, stageLevel, stageLeft + stageWidth, floorLevel);

    // Борта сцены (объем)
    HBRUSH hStageSideBrush = CreateSolidBrush(RGB(90, 20, 20));
    SelectObject(hdc, hStageSideBrush);
    Rectangle(hdc, stageLeft - 20, stageLevel - 10, stageLeft, floorLevel);
    Rectangle(hdc, stageLeft + stageWidth, stageLevel - 10, stageLeft + stageWidth + 20, floorLevel);
    DeleteObject(hStageSideBrush);
    DeleteObject(hStageBrush);
    DeleteObject(hStagePen);

    // 4. Рисуем заднюю стену сцены и занавес
    HBRUSH hBackdropBrush = CreateSolidBrush(RGB(20, 10, 30));
    SelectObject(hdc, hBackdropBrush);
    Rectangle(hdc, stageLeft - 50, 100, stageLeft + stageWidth + 50, stageLevel - 10);
    DeleteObject(hBackdropBrush);

    // Занавес
    HBRUSH hCurtainBrush = CreateSolidBrush(RGB(180, 0, 0));
    HPEN hCurtainPen = CreatePen(PS_SOLID, 2, RGB(120, 0, 0));
    SelectObject(hdc, hCurtainBrush);
    SelectObject(hdc, hCurtainPen);

    // Левый занавес
    POINT leftCurtain[] = { {stageLeft - 50, 100}, {stageLeft - 50, stageLevel - 10}, {stageLeft + 100, stageLevel - 10}, {stageLeft - 20, 250} };
    Polygon(hdc, leftCurtain, 4);

    // Правый занавес
    POINT rightCurtain[] = { {stageLeft + stageWidth + 50, 100}, {stageLeft + stageWidth + 50, stageLevel - 10}, {stageLeft + stageWidth - 100, stageLevel - 10}, {stageLeft + stageWidth + 20, 250} };
    Polygon(hdc, rightCurtain, 4);
    DeleteObject(hCurtainBrush);
    DeleteObject(hCurtainPen);

    // 5. Рисуем осветительные приборы (софиты)
    HBRUSH hSpotlightBrush = CreateSolidBrush(RGB(40, 40, 40));
    SelectObject(hdc, hSpotlightBrush);
    Ellipse(hdc, stageLeft - 70, 50, stageLeft - 10, 110);
    Ellipse(hdc, stageLeft + stageWidth + 10, 50, stageLeft + stageWidth + 70, 110);
    Ellipse(hdc, 1920 / 2 - 30, 30, 1920 / 2 + 30, 90);
    DeleteObject(hSpotlightBrush);

    // 6. Рисуем лучи от софитов (свет на сцене)
    // Имитируем свет с помощью полупрозрачных кистей (через штриховку)
    HBRUSH hLightBrush = CreateHatchBrush(HS_BDIAGONAL, RGB(255, 255, 150));
    SelectObject(hdc, hLightBrush);

    // Луч от центрального софита
    POINT centerLight[] = { {1920 / 2, 90}, {stageLeft + 150, stageLevel}, {stageLeft + stageWidth - 150, stageLevel}, {1920 / 2, 90} };
    Polygon(hdc, centerLight, 4);

    // Лучи от боковых софитов (менее интенсивные)
    HBRUSH hSideLightBrush = CreateHatchBrush(HS_DIAGCROSS, RGB(200, 150, 150));
    SelectObject(hdc, hSideLightBrush);
    POINT leftLight[] = { {stageLeft - 40, 110}, {stageLeft, stageLevel}, {stageLeft + 100, stageLevel}, {stageLeft - 10, 200} };
    Polygon(hdc, leftLight, 4);
    POINT rightLight[] = { {stageLeft + stageWidth + 40, 110}, {stageLeft + stageWidth, stageLevel}, {stageLeft + stageWidth - 100, stageLevel}, {stageLeft + stageWidth + 10, 200} };
    Polygon(hdc, rightLight, 4);

    DeleteObject(hLightBrush);
    DeleteObject(hSideLightBrush);

    // 7. Мелкий декор: Воздушные шарики, колонны
    HBRUSH hBalloonBrush = CreateSolidBrush(RGB(255, 50, 50));
    SelectObject(hdc, hBalloonBrush);
    Ellipse(hdc, 300, 200, 350, 250); // Красный шарик
    hBalloonBrush = CreateSolidBrush(RGB(50, 50, 255));
    SelectObject(hdc, hBalloonBrush);
    Ellipse(hdc, 1600, 180, 1650, 230); // Синий шарик
    DeleteObject(hBalloonBrush);
}

void DrawMainHall() {
    // Основной зал пиццерии
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Детализированный шахматный пол
    HBRUSH hFloor1 = CreateSolidBrush(RGB(80, 40, 30));
    HBRUSH hFloor2 = CreateSolidBrush(RGB(100, 60, 40));
    HPEN hFloorPen = CreatePen(PS_SOLID, 2, RGB(110, 70, 50));
    SelectObject(hdc, hFloorPen);

    int tileSize = 80;
    for (int i = 0; i < 15; i++) {
        for (int j = 0; j < 24; j++) {
            HBRUSH currentBrush = ((i + j) % 2 == 0) ? hFloor1 : hFloor2;
            SelectObject(hdc, currentBrush);
            Rectangle(hdc, j * tileSize, 600 + i * tileSize, (j + 1) * tileSize, 600 + (i + 1) * tileSize);

            // Текстура плитки
            if ((i + j) % 3 == 0) {
                HPEN hTexturePen = CreatePen(PS_SOLID, 1, RGB(70, 35, 25));
                SelectObject(hdc, hTexturePen);
                Ellipse(hdc, j * tileSize + 20, 600 + i * tileSize + 20,
                    j * tileSize + 60, 600 + i * tileSize + 60);
                DeleteObject(hTexturePen);
            }
        }
    }

    // Детализированные столы
    HBRUSH hTableBrush = CreateSolidBrush(RGB(120, 30, 30));
    HPEN hTablePen = CreatePen(PS_SOLID, 3, RGB(150, 40, 40));
    SelectObject(hdc, hTableBrush);
    SelectObject(hdc, hTablePen);

    for (int i = 0; i < 4; i++) {
        int tableX = 300 + i * 400;
        Ellipse(hdc, tableX, 400, tableX + 200, 600);

        // Узор на столах
        HBRUSH hTablePatternBrush = CreateSolidBrush(RGB(140, 40, 40));
        SelectObject(hdc, hTablePatternBrush);
        Ellipse(hdc, tableX + 50, 450, tableX + 150, 550);
        DeleteObject(hTablePatternBrush);
    }

    // Улучшенные стулья
    HBRUSH hChairBrush = CreateSolidBrush(RGB(139, 69, 19));
    HPEN hChairPen = CreatePen(PS_SOLID, 2, RGB(160, 80, 30));
    SelectObject(hdc, hChairBrush);
    SelectObject(hdc, hChairPen);

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int angle = j * 90;
            int chairX = 400 + i * 400 + 120 * cos(angle * 3.14159 / 180);
            int chairY = 500 + 120 * sin(angle * 3.14159 / 180);

            // Спинка стула
            Ellipse(hdc, chairX - 25, chairY - 25, chairX + 25, chairY + 25);

            // Ножки стула
            HPEN hLegPen = CreatePen(PS_SOLID, 2, RGB(100, 50, 20));
            SelectObject(hdc, hLegPen);
            MoveToEx(hdc, chairX - 15, chairY + 20, NULL);
            LineTo(hdc, chairX - 15, chairY + 40);
            MoveToEx(hdc, chairX + 15, chairY + 20, NULL);
            LineTo(hdc, chairX + 15, chairY + 40);
            DeleteObject(hLegPen);
        }
    }

    // Дополнительный декор зала
    // Растения в горшках
    HBRUSH hPotBrush = CreateSolidBrush(RGB(120, 80, 60));
    HBRUSH hPlantBrush = CreateSolidBrush(RGB(50, 150, 50));

    for (int i = 0; i < 6; i++) {
        int potX = 100 + i * 300;
        SelectObject(hdc, hPotBrush);
        Rectangle(hdc, potX, 550, potX + 60, 600);

        SelectObject(hdc, hPlantBrush);
        Ellipse(hdc, potX + 10, 520, potX + 50, 560);
        Ellipse(hdc, potX, 530, potX + 30, 550);
        Ellipse(hdc, potX + 30, 530, potX + 60, 550);
    }

    // Настенные украшения
    HPEN hDecorationPen = CreatePen(PS_SOLID, 2, RGB(200, 150, 100));
    SelectObject(hdc, hDecorationPen);
    for (int i = 0; i < 8; i++) {
        int decX = 150 + i * 200;
        Ellipse(hdc, decX, 200, decX + 100, 250);
        MoveToEx(hdc, decX + 50, 250, NULL);
        LineTo(hdc, decX + 50, 280);
    }

    DeleteObject(hFloor1);
    DeleteObject(hFloor2);
    DeleteObject(hFloorPen);
    DeleteObject(hTableBrush);
    DeleteObject(hTablePen);
    DeleteObject(hChairBrush);
    DeleteObject(hChairPen);
    DeleteObject(hPotBrush);
    DeleteObject(hPlantBrush);
    DeleteObject(hDecorationPen);
}
void DrawKitchen() {
    // Кухня с улучшенной детализацией
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Детализированный кафельный пол
    HBRUSH hTileBrush = CreateSolidBrush(RGB(70, 35, 25));
    HPEN hTilePen = CreatePen(PS_SOLID, 2, RGB(90, 55, 45));
    SelectObject(hdc, hTileBrush);
    SelectObject(hdc, hTilePen);

    for (int i = 0; i < 12; i++) {
        for (int j = 0; j < 20; j++) {
            Rectangle(hdc, j * 100, 600 + i * 50, (j + 1) * 100, 600 + (i + 1) * 50);

            // Затирка между плитками
            if (i > 0 && j > 0) {
                HPEN hGroutPen = CreatePen(PS_SOLID, 1, RGB(60, 40, 30));
                SelectObject(hdc, hGroutPen);
                MoveToEx(hdc, j * 100, 600 + i * 50, NULL);
                LineTo(hdc, (j + 1) * 100, 600 + i * 50);
                MoveToEx(hdc, j * 100, 600 + i * 50, NULL);
                LineTo(hdc, j * 100, 600 + (i + 1) * 50);
                DeleteObject(hGroutPen);
            }
        }
    }

    // Улучшенные кухонные столы
    HBRUSH hCounterBrush = CreateSolidBrush(RGB(60, 60, 70));
    HPEN hCounterPen = CreatePen(PS_SOLID, 3, RGB(80, 80, 90));
    SelectObject(hdc, hCounterBrush);
    SelectObject(hdc, hCounterPen);

    Rectangle(hdc, 200, 400, 800, 500);
    Rectangle(hdc, 1000, 400, 1600, 500);

    // Фартук столешницы
    HBRUSH hBacksplashBrush = CreateSolidBrush(RGB(80, 80, 100));
    SelectObject(hdc, hBacksplashBrush);
    Rectangle(hdc, 200, 350, 800, 400);
    Rectangle(hdc, 1000, 350, 1600, 400);

    // Узор на фартуке
    HPEN hBacksplashPen = CreatePen(PS_SOLID, 1, RGB(100, 100, 120));
    SelectObject(hdc, hBacksplashPen);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 2; j++) {
            Ellipse(hdc, 250 + i * 100, 360 + j * 30, 290 + i * 100, 390 + j * 30);
            Ellipse(hdc, 1050 + i * 100, 360 + j * 30, 1090 + i * 100, 390 + j * 30);
        }
    }
    DeleteObject(hBacksplashPen);
    DeleteObject(hBacksplashBrush);

    // Детализированные конфорки плиты
    HBRUSH hBurnerBrush = CreateSolidBrush(RGB(30, 30, 40));
    HBRUSH hBurnerRingBrush = CreateSolidBrush(RGB(50, 50, 60));
    SelectObject(hdc, hBurnerBrush);

    for (int i = 0; i < 4; i++) {
        // Основная конфорка
        Ellipse(hdc, 300 + i * 150, 425, 350 + i * 150, 475);
        Ellipse(hdc, 1100 + i * 150, 425, 1150 + i * 150, 475);

        // Кольцо конфорки
        SelectObject(hdc, hBurnerRingBrush);
        Ellipse(hdc, 305 + i * 150, 430, 345 + i * 150, 470);
        Ellipse(hdc, 1105 + i * 150, 430, 1145 + i * 150, 470);

        // Переключатели
        HPEN hKnobPen = CreatePen(PS_SOLID, 2, RGB(180, 180, 180));
        SelectObject(hdc, hKnobPen);
        Ellipse(hdc, 320 + i * 150, 380, 330 + i * 150, 390);
        Ellipse(hdc, 1120 + i * 150, 380, 1130 + i * 150, 390);
        DeleteObject(hKnobPen);
    }

    // Улучшенные духовки
    HBRUSH hOvenBrush = CreateSolidBrush(RGB(80, 80, 90));
    HPEN hOvenPen = CreatePen(PS_SOLID, 3, RGB(60, 60, 70));
    SelectObject(hdc, hOvenBrush);
    SelectObject(hdc, hOvenPen);

    Rectangle(hdc, 250, 300, 350, 400);
    Rectangle(hdc, 1450, 300, 1550, 400);

    // Ручки духовок
    HPEN hHandlePen = CreatePen(PS_SOLID, 4, RGB(180, 180, 180));
    SelectObject(hdc, hHandlePen);
    MoveToEx(hdc, 270, 320, NULL);
    LineTo(hdc, 330, 320);
    MoveToEx(hdc, 1470, 320, NULL);
    LineTo(hdc, 1530, 320);

    // Стекло духовки
    HBRUSH hOvenWindowBrush = CreateSolidBrush(RGB(200, 200, 220));
    SelectObject(hdc, hOvenWindowBrush);
    Rectangle(hdc, 260, 340, 340, 390);
    Rectangle(hdc, 1460, 340, 1540, 390);

    // Кухонная утварь
    HBRUSH hUtensilBrush = CreateSolidBrush(RGB(180, 180, 200));
    SelectObject(hdc, hUtensilBrush);

    // Кастрюли
    Ellipse(hdc, 180, 420, 220, 460);
    Ellipse(hdc, 1580, 420, 1620, 460);

    // Сковородки
    Ellipse(hdc, 230, 420, 270, 450);
    Ellipse(hdc, 1630, 420, 1670, 450);

    // Навесные шкафы
    HBRUSH hCabinetBrush = CreateSolidBrush(RGB(70, 70, 80));
    SelectObject(hdc, hCabinetBrush);
    Rectangle(hdc, 150, 200, 850, 300);
    Rectangle(hdc, 950, 200, 1650, 300);

    // Ручки шкафов
    SelectObject(hdc, hHandlePen);
    for (int i = 0; i < 7; i++) {
        MoveToEx(hdc, 200 + i * 100, 250, NULL);
        LineTo(hdc, 220 + i * 100, 250);
        MoveToEx(hdc, 1000 + i * 100, 250, NULL);
        LineTo(hdc, 1020 + i * 100, 250);
    }

    DeleteObject(hTileBrush);
    DeleteObject(hTilePen);
    DeleteObject(hCounterBrush);
    DeleteObject(hCounterPen);
    DeleteObject(hBurnerBrush);
    DeleteObject(hBurnerRingBrush);
    DeleteObject(hOvenBrush);
    DeleteObject(hOvenPen);
    DeleteObject(hHandlePen);
    DeleteObject(hOvenWindowBrush);
    DeleteObject(hUtensilBrush);
    DeleteObject(hCabinetBrush);
}

void DrawDiningRoom() {
    // Столовая с улучшенной детализацией
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Детализированный паркетный пол
    HBRUSH hFloorBrush = CreateSolidBrush(RGB(90, 50, 35));
    HPEN hFloorPen = CreatePen(PS_SOLID, 3, RGB(110, 70, 55));
    SelectObject(hdc, hFloorBrush);
    SelectObject(hdc, hFloorPen);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 12; j++) {
            Rectangle(hdc, j * 160, 600 + i * 80, (j + 1) * 160, 600 + (i + 1) * 80);

            // Текстура древесины
            HPEN hWoodGrainPen = CreatePen(PS_SOLID, 1, RGB(70, 40, 25));
            SelectObject(hdc, hWoodGrainPen);
            for (int k = 0; k < 3; k++) {
                MoveToEx(hdc, j * 160 + 20, 600 + i * 80 + 20 + k * 15, NULL);
                LineTo(hdc, (j + 1) * 160 - 20, 600 + i * 80 + 20 + k * 15);
            }
            DeleteObject(hWoodGrainPen);
        }
    }

    // Улучшенные обеденные столы
    HBRUSH hTableBrush = CreateSolidBrush(RGB(120, 30, 30));
    HPEN hTablePen = CreatePen(PS_SOLID, 4, RGB(150, 40, 40));
    SelectObject(hdc, hTableBrush);
    SelectObject(hdc, hTablePen);

    Rectangle(hdc, 200, 350, 800, 450);
    Rectangle(hdc, 1000, 350, 1600, 450);

    // Скатерть
    HBRUSH hTableclothBrush = CreateSolidBrush(RGB(180, 200, 220));
    HPEN hTableclothPen = CreatePen(PS_SOLID, 2, RGB(160, 180, 200));
    SelectObject(hdc, hTableclothBrush);
    SelectObject(hdc, hTableclothPen);

    Rectangle(hdc, 180, 340, 820, 360);
    Rectangle(hdc, 980, 340, 1620, 360);

    // Узор на скатерти
    HPEN hPatternPen = CreatePen(PS_SOLID, 1, RGB(140, 160, 180));
    SelectObject(hdc, hPatternPen);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 2; j++) {
            Ellipse(hdc, 220 + i * 100, 345 + j * 5, 240 + i * 100, 355 + j * 5);
            Ellipse(hdc, 1020 + i * 100, 345 + j * 5, 1040 + i * 100, 355 + j * 5);
        }
    }
    DeleteObject(hPatternPen);

    // Детализированные скамьи
    HBRUSH hBenchBrush = CreateSolidBrush(RGB(139, 69, 19));
    HPEN hBenchPen = CreatePen(PS_SOLID, 3, RGB(160, 80, 30));
    SelectObject(hdc, hBenchBrush);
    SelectObject(hdc, hBenchPen);

    Rectangle(hdc, 200, 300, 800, 320);
    Rectangle(hdc, 200, 480, 800, 500);
    Rectangle(hdc, 1000, 300, 1600, 320);
    Rectangle(hdc, 1000, 480, 1600, 500);

    // Ножки скамеек
    HBRUSH hBenchLegBrush = CreateSolidBrush(RGB(100, 50, 20));
    SelectObject(hdc, hBenchLegBrush);
    for (int i = 0; i < 3; i++) {
        Rectangle(hdc, 250 + i * 200, 500, 270 + i * 200, 520);
        Rectangle(hdc, 1050 + i * 200, 500, 1070 + i * 200, 520);
        Rectangle(hdc, 250 + i * 200, 300, 270 + i * 200, 280);
        Rectangle(hdc, 1050 + i * 200, 300, 1070 + i * 200, 280);
    }

    // Сервировка столов
    HBRUSH hPlateBrush = CreateSolidBrush(RGB(240, 240, 240));
    HBRUSH hCupBrush = CreateSolidBrush(RGB(200, 150, 100));

    for (int i = 0; i < 5; i++) {
        // Тарелки
        SelectObject(hdc, hPlateBrush);
        Ellipse(hdc, 280 + i * 120, 380, 320 + i * 120, 420);
        Ellipse(hdc, 1080 + i * 120, 380, 1120 + i * 120, 420);

        // Чашки
        SelectObject(hdc, hCupBrush);
        Ellipse(hdc, 300 + i * 120, 360, 320 + i * 120, 380);
        Ellipse(hdc, 1100 + i * 120, 360, 1120 + i * 120, 380);
        Rectangle(hdc, 305 + i * 120, 350, 315 + i * 120, 360);
        Rectangle(hdc, 1105 + i * 120, 350, 1115 + i * 120, 360);
    }

    // Настенные светильники
    HBRUSH hSconceBrush = CreateSolidBrush(RGB(200, 180, 100));
    SelectObject(hdc, hSconceBrush);
    for (int i = 0; i < 8; i++) {
        Ellipse(hdc, 150 + i * 200, 250, 190 + i * 200, 290);

        // Свет от светильников
        HPEN hLightPen = CreatePen(PS_SOLID, 2, RGB(255, 240, 180));
        SelectObject(hdc, hLightPen);
        MoveToEx(hdc, 170 + i * 200, 290, NULL);
        LineTo(hdc, 170 + i * 200, 320);
        MoveToEx(hdc, 160 + i * 200, 295, NULL);
        LineTo(hdc, 150 + i * 200, 310);
        MoveToEx(hdc, 180 + i * 200, 295, NULL);
        LineTo(hdc, 190 + i * 200, 310);
        DeleteObject(hLightPen);
    }

    DeleteObject(hFloorBrush);
    DeleteObject(hFloorPen);
    DeleteObject(hTableBrush);
    DeleteObject(hTablePen);
    DeleteObject(hTableclothBrush);
    DeleteObject(hTableclothPen);
    DeleteObject(hBenchBrush);
    DeleteObject(hBenchPen);
    DeleteObject(hBenchLegBrush);
    DeleteObject(hPlateBrush);
    DeleteObject(hCupBrush);
    DeleteObject(hSconceBrush);
}

void DrawStorageRoom() {
    // Склад
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Бетонный пол с текстурой
    HBRUSH hFloorBrush = CreateSolidBrush(RGB(60, 40, 30));
    HPEN hFloorPen = CreatePen(PS_SOLID, 1, RGB(80, 60, 50));
    SelectObject(hdc, hFloorBrush);
    SelectObject(hdc, hFloorPen);
    Rectangle(hdc, 0, 600, 1920, 1080);

    // Текстура бетонных плит
    HPEN hGridPen = CreatePen(PS_SOLID, 1, RGB(70, 50, 40));
    SelectObject(hdc, hGridPen);
    for (int x = 0; x < 1920; x += 80) {
        MoveToEx(hdc, x, 600, NULL);
        LineTo(hdc, x, 1080);
    }
    for (int y = 600; y < 1080; y += 80) {
        MoveToEx(hdc, 0, y, NULL);
        LineTo(hdc, 1920, y);
    }

    // Трещины на полу
    HPEN hCrackPen = CreatePen(PS_SOLID, 2, RGB(40, 30, 20));
    SelectObject(hdc, hCrackPen);
    for (int i = 0; i < 15; i++) {
        int startX = rand() % 1920;
        int startY = 600 + rand() % 480;
        MoveToEx(hdc, startX, startY, NULL);
        for (int j = 0; j < 3; j++) {
            LineTo(hdc, startX + rand() % 50 - 25, startY + rand() % 30);
        }
    }

    // Стеллажи с большей детализацией
    HBRUSH hShelfBrush = CreateSolidBrush(RGB(80, 50, 40));
    HBRUSH hShelfDarkBrush = CreateSolidBrush(RGB(60, 35, 30));
    HPEN hShelfPen = CreatePen(PS_SOLID, 2, RGB(40, 25, 20));

    for (int i = 0; i < 5; i++) {
        int shelfX = 200 + i * 300;

        // Основная стойка
        SelectObject(hdc, hShelfDarkBrush);
        SelectObject(hdc, hShelfPen);
        Rectangle(hdc, shelfX, 300, shelfX + 200, 500);

        // Полки
        SelectObject(hdc, hShelfBrush);
        Rectangle(hdc, shelfX, 350, shelfX + 200, 355);
        Rectangle(hdc, shelfX, 400, shelfX + 200, 405);
        Rectangle(hdc, shelfX, 450, shelfX + 200, 455);

        // Ножки стеллажа
        Rectangle(hdc, shelfX, 500, shelfX + 10, 520);
        Rectangle(hdc, shelfX + 190, 500, shelfX + 200, 520);
    }

    // Ящики разных размеров
    HBRUSH hBoxBrush = CreateSolidBrush(RGB(139, 69, 19));
    HBRUSH hBoxDarkBrush = CreateSolidBrush(RGB(109, 49, 9));
    HPEN hBoxPen = CreatePen(PS_SOLID, 1, RGB(100, 50, 10));

    for (int i = 0; i < 12; i++) {
        int boxX = 80 + (i % 6) * 160;
        int boxY = 150 + (i / 6) * 120;
        int boxWidth = 120 + rand() % 40;
        int boxHeight = 80 + rand() % 30;

        // Тень ящика
        SelectObject(hdc, hBoxDarkBrush);
        Rectangle(hdc, boxX + 5, boxY + 5, boxX + boxWidth + 5, boxY + boxHeight + 5);

        // Сам ящик
        SelectObject(hdc, hBoxBrush);
        SelectObject(hdc, hBoxPen);
        Rectangle(hdc, boxX, boxY, boxX + boxWidth, boxY + boxHeight);

        // Линии на ящиках (доски)
        for (int j = 1; j < 3; j++) {
            MoveToEx(hdc, boxX, boxY + j * (boxHeight / 3), NULL);
            LineTo(hdc, boxX + boxWidth, boxY + j * (boxHeight / 3));
        }
    }

    // Пыльные лучи света
    HPEN hLightPen = CreatePen(PS_SOLID, 1, RGB(100, 100, 150, 50));
    SelectObject(hdc, hLightPen);
    for (int i = 0; i < 3; i++) {
        int lightX = 300 + i * 500;
        for (int j = 0; j < 5; j++) {
            MoveToEx(hdc, lightX, 0, NULL);
            LineTo(hdc, lightX + rand() % 100 - 50, 600);
        }
    }

    // Паутина в углах
    HPEN hWebPen = CreatePen(PS_SOLID, 1, RGB(150, 150, 150));
    SelectObject(hdc, hWebPen);
    for (int i = 0; i < 4; i++) {
        int cornerX = (i % 2) * 1920;
        int cornerY = (i / 2) * 600;
        for (int j = 0; j < 3; j++) {
            MoveToEx(hdc, cornerX, cornerY, NULL);
            for (int k = 0; k < 5; k++) {
                LineTo(hdc, cornerX + (rand() % 100) * (i % 2 ? -1 : 1),
                    cornerY + (rand() % 100) * (i / 2 ? -1 : 1));
            }
        }
    }

    // Очистка объектов
    DeleteObject(hFloorBrush);
    DeleteObject(hFloorPen);
    DeleteObject(hGridPen);
    DeleteObject(hCrackPen);
    DeleteObject(hShelfBrush);
    DeleteObject(hShelfDarkBrush);
    DeleteObject(hShelfPen);
    DeleteObject(hBoxBrush);
    DeleteObject(hBoxDarkBrush);
    DeleteObject(hBoxPen);
    DeleteObject(hLightPen);
    DeleteObject(hWebPen);
}

void DrawArcadeRoom() {
    // Игровая комната с аркадными автоматами
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Неоновые полосы на стенах
    HPEN hNeonPen = CreatePen(PS_SOLID, 3, RGB(255, 50, 100));
    SelectObject(hdc, hNeonPen);
    for (int i = 0; i < 4; i++) {
        MoveToEx(hdc, 50 + i * 600, 100, NULL);
        LineTo(hdc, 50 + i * 600, 200);
    }

    // Яркий ковер с узором
    HBRUSH hCarpetBrush = CreateSolidBrush(RGB(120, 30, 30));
    HBRUSH hCarpetPatternBrush = CreateSolidBrush(RGB(150, 50, 50));
    SelectObject(hdc, hCarpetBrush);
    Rectangle(hdc, 100, 500, 1820, 1000);

    // Сложный узор на ковре
    HPEN hPatternPen = CreatePen(PS_SOLID, 2, RGB(180, 60, 60));
    SelectObject(hdc, hPatternPen);
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            int centerX = 200 + i * 200;
            int centerY = 550 + j * 100;

            // Основной круг
            SelectObject(hdc, hCarpetPatternBrush);
            Ellipse(hdc, centerX - 25, centerY - 25, centerX + 25, centerY + 25);

            // Внутренний круг
            HBRUSH hInnerBrush = CreateSolidBrush(RGB(200, 80, 80));
            SelectObject(hdc, hInnerBrush);
            Ellipse(hdc, centerX - 15, centerY - 15, centerX + 15, centerY + 15);
            DeleteObject(hInnerBrush);
        }
    }

    // Аркадные автоматы с большей детализацией
    HBRUSH hArcadeBrush = CreateSolidBrush(RGB(60, 60, 70));
    HBRUSH hArcadeDarkBrush = CreateSolidBrush(RGB(40, 40, 50));
    HPEN hArcadePen = CreatePen(PS_SOLID, 2, RGB(30, 30, 40));

    for (int i = 0; i < 6; i++) {
        int machineX = 300 + i * 250;

        // Тень автомата
        SelectObject(hdc, hArcadeDarkBrush);
        Rectangle(hdc, machineX + 5, 305, machineX + 155, 505);

        // Основной корпус
        SelectObject(hdc, hArcadeBrush);
        SelectObject(hdc, hArcadePen);
        Rectangle(hdc, machineX, 300, machineX + 150, 500);

        // Верхняя панель
        HBRUSH hTopBrush = CreateSolidBrush(RGB(80, 80, 90));
        SelectObject(hdc, hTopBrush);
        Rectangle(hdc, machineX, 300, machineX + 150, 320);
        DeleteObject(hTopBrush);

        // Экран автомата с градиентом
        HBRUSH hScreenBrush = CreateSolidBrush(RGB(20, 50, 80));
        SelectObject(hdc, hScreenBrush);
        Rectangle(hdc, machineX + 15, 330, machineX + 135, 390);

        // Отражение на экране
        HPEN hGlarePen = CreatePen(PS_SOLID, 1, RGB(100, 150, 200));
        SelectObject(hdc, hGlarePen);
        MoveToEx(hdc, machineX + 120, 335, NULL);
        LineTo(hdc, machineX + 130, 335);
        LineTo(hdc, machineX + 125, 345);

        // Кнопки с бликами
        HBRUSH hButtonBrush = CreateSolidBrush(RGB(200, 50, 50));
        HBRUSH hButtonLightBrush = CreateSolidBrush(RGB(255, 100, 100));

        // Красные кнопки
        SelectObject(hdc, hButtonBrush);
        Ellipse(hdc, machineX + 40, 420, machineX + 60, 440);
        Ellipse(hdc, machineX + 90, 420, machineX + 110, 440);

        // Блики на кнопках
        SelectObject(hdc, hButtonLightBrush);
        Ellipse(hdc, machineX + 43, 423, machineX + 48, 428);
        Ellipse(hdc, machineX + 93, 423, machineX + 98, 428);

        // Джойстик
        HBRUSH hJoystickBrush = CreateSolidBrush(RGB(50, 50, 50));
        SelectObject(hdc, hJoystickBrush);
        Rectangle(hdc, machineX + 70, 450, machineX + 80, 470);
        Ellipse(hdc, machineX + 65, 445, machineX + 85, 465);

        DeleteObject(hScreenBrush);
        DeleteObject(hButtonBrush);
        DeleteObject(hButtonLightBrush);
        DeleteObject(hJoystickBrush);
        DeleteObject(hGlarePen);
    }

    // Монеты на полу
    HBRUSH hCoinBrush = CreateSolidBrush(RGB(255, 215, 0));
    SelectObject(hdc, hCoinBrush);
    for (int i = 0; i < 20; i++) {
        int coinX = 200 + rand() % 1520;
        int coinY = 520 + rand() % 380;
        Ellipse(hdc, coinX, coinY, coinX + 8, coinY + 8);
    }

    // Неоновые надписи
    HPEN hTextPen = CreatePen(PS_SOLID, 2, RGB(255, 100, 255));
    SelectObject(hdc, hTextPen);
    for (int i = 0; i < 3; i++) {
        int textX = 400 + i * 500;
        MoveToEx(hdc, textX, 150, NULL);
        LineTo(hdc, textX + 30, 150);
        LineTo(hdc, textX + 15, 170);
        LineTo(hdc, textX, 150);
    }

    DeleteObject(hCarpetBrush);
    DeleteObject(hCarpetPatternBrush);
    DeleteObject(hPatternPen);
    DeleteObject(hArcadeBrush);
    DeleteObject(hArcadeDarkBrush);
    DeleteObject(hArcadePen);
    DeleteObject(hCoinBrush);
    DeleteObject(hTextPen);
    DeleteObject(hNeonPen);
}

void DrawBackstage() {
    // Закулисье/служебное помещение
    HBRUSH hDarkBrush = CreateSolidBrush(RGB(45, 20, 50));
    SelectObject(hdc, hDarkBrush);
    Rectangle(hdc, 0, 0, 1920, 1080);
    DeleteObject(hDarkBrush);

    // Грубый бетонный пол с текстурой
    HBRUSH hFloorBrush = CreateSolidBrush(RGB(50, 35, 25));
    HPEN hFloorPen = CreatePen(PS_SOLID, 1, RGB(60, 45, 35));
    SelectObject(hdc, hFloorBrush);
    SelectObject(hdc, hFloorPen);
    Rectangle(hdc, 0, 600, 1920, 1080);

    // Текстура плит
    HPEN hGridPen = CreatePen(PS_SOLID, 1, RGB(40, 25, 15));
    SelectObject(hdc, hGridPen);
    for (int x = 0; x < 1920; x += 100) {
        MoveToEx(hdc, x, 600, NULL);
        LineTo(hdc, x, 1080);
    }
    for (int y = 600; y < 1080; y += 100) {
        MoveToEx(hdc, 0, y, NULL);
        LineTo(hdc, 1920, y);
    }

    // Неровности и трещины пола
    HPEN hCrackPen = CreatePen(PS_SOLID, 2, RGB(30, 20, 15));
    SelectObject(hdc, hCrackPen);
    for (int i = 0; i < 25; i++) {
        int x1 = rand() % 1920;
        int y1 = 600 + rand() % 200;
        MoveToEx(hdc, x1, y1, NULL);
        for (int j = 0; j < 4; j++) {
            LineTo(hdc, x1 + rand() % 80 - 40, y1 + rand() % 60);
        }
    }

    // Костюмы на вешалках с детализацией
    HBRUSH hCostumeBrush = CreateSolidBrush(RGB(139, 69, 19));
    HBRUSH hCostumeDarkBrush = CreateSolidBrush(RGB(109, 49, 9));
    HPEN hHangerPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));

    for (int i = 0; i < 4; i++) {
        int rackX = 400 + i * 300;

        // Вешалка
        SelectObject(hdc, hHangerPen);
        MoveToEx(hdc, rackX, 350, NULL);
        LineTo(hdc, rackX + 100, 350);
        MoveToEx(hdc, rackX + 50, 350, NULL);
        LineTo(hdc, rackX + 50, 400);

        // Костюм с тенями
        SelectObject(hdc, hCostumeDarkBrush);
        Ellipse(hdc, rackX + 45, 400, rackX + 55, 450);
        Rectangle(hdc, rackX + 45, 450, rackX + 55, 550);

        SelectObject(hdc, hCostumeBrush);
        Ellipse(hdc, rackX + 40, 400, rackX + 60, 430);
        Rectangle(hdc, rackX + 40, 430, rackX + 60, 540);

        // Детали костюма
        HPEN hDetailPen = CreatePen(PS_SOLID, 1, RGB(100, 50, 0));
        SelectObject(hdc, hDetailPen);
        MoveToEx(hdc, rackX + 40, 450, NULL);
        LineTo(hdc, rackX + 60, 450);
        MoveToEx(hdc, rackX + 40, 480, NULL);
        LineTo(hdc, rackX + 60, 480);

        DeleteObject(hDetailPen);
    }

    // Зеркало с рамой и лампочками
    HBRUSH hMirrorBrush = CreateSolidBrush(RGB(180, 180, 200));
    HBRUSH hFrameBrush = CreateSolidBrush(RGB(120, 100, 80));
    HPEN hFramePen = CreatePen(PS_SOLID, 3, RGB(80, 60, 40));

    // Рама зеркала
    SelectObject(hdc, hFrameBrush);
    SelectObject(hdc, hFramePen);
    Rectangle(hdc, 1390, 290, 1710, 510);

    // Зеркало
    SelectObject(hdc, hMirrorBrush);
    Rectangle(hdc, 1400, 300, 1700, 500);

    // Отражение в зеркале (упрощенное)
    HPEN hReflectionPen = CreatePen(PS_SOLID, 1, RGB(100, 100, 150));
    SelectObject(hdc, hReflectionPen);
    Ellipse(hdc, 1500, 350, 1600, 450);

    // Лампочки вокруг зеркала с свечением
    HBRUSH hBulbBrush = CreateSolidBrush(RGB(255, 255, 150));
    HBRUSH hGlowBrush = CreateSolidBrush(RGB(255, 255, 100, 50));

    for (int i = 0; i < 12; i++) {
        int angle = i * 30;
        int x = 1550 + 120 * cos(angle * 3.14159 / 180);
        int y = 400 + 120 * sin(angle * 3.14159 / 180);

        // Свечение
        SelectObject(hdc, hGlowBrush);
        Ellipse(hdc, x - 15, y - 15, x + 15, y + 15);

        // Лампочка
        SelectObject(hdc, hBulbBrush);
        Ellipse(hdc, x - 8, y - 8, x + 8, y + 8);
    }

    // Гримерный стол
    HBRUSH hTableBrush = CreateSolidBrush(RGB(90, 70, 50));
    SelectObject(hdc, hTableBrush);
    Rectangle(hdc, 600, 550, 1100, 580);
    Rectangle(hdc, 600, 580, 1100, 700);

    // Косметика на столе
    HBRUSH hMakeupBrush = CreateSolidBrush(RGB(255, 100, 150));
    for (int i = 0; i < 5; i++) {
        int itemX = 650 + i * 100;
        Ellipse(hdc, itemX, 560, itemX + 20, 570);
    }

    // Театральный реквизит
    HBRUSH hPropBrush = CreateSolidBrush(RGB(200, 50, 50));
    SelectObject(hdc, hPropBrush);
    for (int i = 0; i < 3; i++) {
        int propX = 200 + i * 150;
        Ellipse(hdc, propX, 400, propX + 50, 450);
        Rectangle(hdc, propX + 20, 450, propX + 30, 500);
    }

    // Тени и освещение
    HPEN hShadowPen = CreatePen(PS_SOLID, 1, RGB(30, 20, 40));
    SelectObject(hdc, hShadowPen);
    for (int i = 0; i < 8; i++) {
        MoveToEx(hdc, 100 + i * 200, 300, NULL);
        LineTo(hdc, 120 + i * 200, 320);
    }

    DeleteObject(hFloorBrush);
    DeleteObject(hFloorPen);
    DeleteObject(hGridPen);
    DeleteObject(hCrackPen);
    DeleteObject(hCostumeBrush);
    DeleteObject(hCostumeDarkBrush);
    DeleteObject(hHangerPen);
    DeleteObject(hMirrorBrush);
    DeleteObject(hFrameBrush);
    DeleteObject(hFramePen);
    DeleteObject(hReflectionPen);
    DeleteObject(hBulbBrush);
    DeleteObject(hGlowBrush);
    DeleteObject(hTableBrush);
    DeleteObject(hMakeupBrush);
    DeleteObject(hPropBrush);
    DeleteObject(hShadowPen);
}

// Функция для рисования градиентного фона
void DrawGradientBackground(HDC hdc, COLORREF startColor, COLORREF endColor, RECT rect) {
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    for (int y = 0; y < height; y++) {
        float ratio = (float)y / height;
        int r = GetRValue(startColor) + ratio * (GetRValue(endColor) - GetRValue(startColor));
        int g = GetGValue(startColor) + ratio * (GetGValue(endColor) - GetGValue(startColor));
        int b = GetBValue(startColor) + ratio * (GetBValue(endColor) - GetBValue(startColor));

        COLORREF color = RGB(r, g, b);
        HBRUSH brush = CreateSolidBrush(color);
        RECT lineRect = { rect.left, rect.top + y, rect.right, rect.top + y + 1 };
        FillRect(hdc, &lineRect, brush);
        DeleteObject(brush);
    }
}

// Функция для рисования блестящего текста с эффектом свечения
// Улучшенная функция для рисования текста с прозрачным фоном
void DrawShinyText(HDC hdc, const std::wstring& text, int x, int y, int size,
    COLORREF textColor, COLORREF glowColor, int glowSize = 5) {
    // Сохраняем текущий режим фона
    int oldBkMode = SetBkMode(hdc, TRANSPARENT);

    HFONT hFont = CreateFont(size, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, VARIABLE_PITCH, L"Arial");

    HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
    SetTextAlign(hdc, TA_CENTER);

    // Рисуем свечение (несколько слоев с размытием)
    SetTextColor(hdc, glowColor);
    for (int i = -glowSize; i <= glowSize; i++) {
        for (int j = -glowSize; j <= glowSize; j++) {
            if (i != 0 || j != 0) { // Пропускаем центральную позицию
                TextOut(hdc, x + i, y + j, text.c_str(), text.length());
            }
        }
    }

    // Рисуем основной текст
    SetTextColor(hdc, textColor);
    TextOut(hdc, x, y, text.c_str(), text.length());

    // Восстанавливаем предыдущие настройки
    SelectObject(hdc, oldFont);
    SetBkMode(hdc, oldBkMode);
    DeleteObject(hFont);
}

// Функция для рисования частиц/звездочек
void DrawParticles(HDC hdc, int count, RECT area) {
    for (int i = 0; i < count; i++) {
        int x = area.left + rand() % (area.right - area.left);
        int y = area.top + rand() % (area.bottom - area.top);
        int size = 2 + rand() % 5;

        COLORREF colors[] = { RGB(255, 255, 200), RGB(200, 255, 255), RGB(255, 200, 255) };
        COLORREF color = colors[rand() % 3];

        HBRUSH brush = CreateSolidBrush(color);
        SelectObject(hdc, brush);
        Ellipse(hdc, x - size, y - size, x + size, y + size);
        DeleteObject(brush);
    }
}

// Баннер главного экрана
void DrawMainMenuBanner(HDC hdc, const std::wstring& mainText, const std::wstring& subText) {
    RECT fullScreen = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

    // Градиентный фон от темно-фиолетового к синему
    DrawGradientBackground(hdc, RGB(25, 10, 40), RGB(15, 30, 80), fullScreen);

    // Рисуем частицы (звездочки)
    DrawParticles(hdc, 100, fullScreen);

    // Главная надпись - большой и эффектный текст
    DrawShinyText(hdc, mainText, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 3,
        120, RGB(255, 215, 0), RGB(255, 140, 0), 8);

    // Дополнительная надпись
    DrawShinyText(hdc, subText, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 50,
        48, RGB(200, 200, 255), RGB(100, 100, 200), 4);

    // Декоративные элементы - рамка
    HPEN goldPen = CreatePen(PS_SOLID, 3, RGB(255, 215, 0));
    HPEN oldPen = (HPEN)SelectObject(hdc, goldPen);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));

    int padding = 50;
    RoundRect(hdc, padding, padding, SCREEN_WIDTH - padding, SCREEN_HEIGHT - padding, 20, 20);

    SelectObject(hdc, oldPen);
    DeleteObject(goldPen);
}

// Баннер уровня
void DrawLevelBanner(HDC hdc, const std::wstring& levelText, const std::wstring& description) {
    RECT fullScreen = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

    // Градиентный фон от зеленого к темно-зеленому (игровая тематика)
    DrawGradientBackground(hdc, RGB(30, 80, 40), RGB(10, 40, 20), fullScreen);

    // Декоративные шестеренки/механические элементы
    HPEN gearPen = CreatePen(PS_SOLID, 2, RGB(100, 200, 100));
    HPEN oldPen = (HPEN)SelectObject(hdc, gearPen);

    // Рисуем схематичные шестеренки по углам
    for (int i = 0; i < 4; i++) {
        int x = (i % 2 == 0) ? 150 : SCREEN_WIDTH - 150;
        int y = (i < 2) ? 150 : SCREEN_HEIGHT - 150;

        for (int r = 0; r < 360; r += 30) {
            double angle = r * 3.14159 / 180;
            int x1 = x + 40 * cos(angle);
            int y1 = y + 40 * sin(angle);
            int x2 = x + 60 * cos(angle);
            int y2 = y + 60 * sin(angle);
            MoveToEx(hdc, x1, y1, NULL);
            LineTo(hdc, x2, y2);
        }
        Ellipse(hdc, x - 40, y - 40, x + 40, y + 40);
    }

    SelectObject(hdc, oldPen);
    DeleteObject(gearPen);

    // Главная надпись уровня
    DrawShinyText(hdc, levelText, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 3,
        90, RGB(150, 255, 150), RGB(50, 200, 50), 6);

    // Описание уровня
    DrawShinyText(hdc, description, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 30,
        36, RGB(200, 255, 200), RGB(100, 200, 100), 3);

    // Прогресс-бар (декоративный)
    int barWidth = 600;
    int barHeight = 20;
    RECT progressBar = { SCREEN_WIDTH / 2 - barWidth / 2, SCREEN_HEIGHT / 2 + 100,
                       SCREEN_WIDTH / 2 + barWidth / 2, SCREEN_HEIGHT / 2 + 100 + barHeight };

    HBRUSH bgBrush = CreateSolidBrush(RGB(50, 50, 50));
    FillRect(hdc, &progressBar, bgBrush);
    DeleteObject(bgBrush);

    HBRUSH progressBrush = CreateSolidBrush(RGB(100, 255, 100));
    RECT progressFill = { progressBar.left, progressBar.top,
                        progressBar.left + barWidth / 3, progressBar.bottom };
    FillRect(hdc, &progressFill, progressBrush);
    DeleteObject(progressBrush);
}

// Баннер победы
void DrawVictoryBanner(HDC hdc, const std::wstring& victoryText, const std::wstring& praiseText) {
    RECT fullScreen = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

    // Яркий золотой градиент для победы
    DrawGradientBackground(hdc, RGB(255, 215, 0), RGB(255, 140, 0), fullScreen);

    // Конфетти/праздничные элементы
    for (int i = 0; i < 200; i++) {
        int x = rand() % SCREEN_WIDTH;
        int y = rand() % SCREEN_HEIGHT;
        int size = 3 + rand() % 8;

        COLORREF confettiColors[] = {
            RGB(255, 50, 50), RGB(50, 255, 50), RGB(50, 50, 255),
            RGB(255, 255, 50), RGB(255, 50, 255), RGB(50, 255, 255)
        };
        COLORREF color = confettiColors[rand() % 6];

        HBRUSH brush = CreateSolidBrush(color);
        SelectObject(hdc, brush);

        // Разные формы конфетти
        if (rand() % 3 == 0) {
            Ellipse(hdc, x - size, y - size, x + size, y + size);
        }
        else if (rand() % 3 == 1) {
            Rectangle(hdc, x - size, y - size, x + size, y + size);
        }
        else {
            POINT triangle[3] = { {x, y - size}, {x - size, y + size}, {x + size, y + size} };
            Polygon(hdc, triangle, 3);
        }

        DeleteObject(brush);
    }

    // Главная надпись победы
    DrawShinyText(hdc, victoryText, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 3,
        100, RGB(255, 255, 255), RGB(255, 215, 0), 10);

    // Текст похвалы
    DrawShinyText(hdc, praiseText, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 50,
        42, RGB(255, 255, 200), RGB(255, 200, 100), 5);

    // Лавровый венок/корона
    HPEN crownPen = CreatePen(PS_SOLID, 3, RGB(100, 50, 0));
    HPEN oldPen = (HPEN)SelectObject(hdc, crownPen);

    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 3 - 100;

    // Рисуем корону
    POINT crown[7] = {
        {centerX - 80, centerY + 40},
        {centerX - 60, centerY},
        {centerX - 30, centerY + 20},
        {centerX, centerY},
        {centerX + 30, centerY + 20},
        {centerX + 60, centerY},
        {centerX + 80, centerY + 40}
    };
    Polygon(hdc, crown, 7);

    SelectObject(hdc, oldPen);
    DeleteObject(crownPen);
}

// Функция для отображения баннера с анимацией (опционально)
void ShowAnimatedBanner(HDC hdc, void (*bannerFunc)(HDC, const std::wstring&, const std::wstring&),
    const std::wstring& mainText, const std::wstring& subText, int duration = 3000) {
    // Простая анимация появления
    for (int alpha = 0; alpha <= 255; alpha += 5) {
        // Здесь можно добавить логику альфа-смешения, если нужно плавное появление
        bannerFunc(hdc, mainText, subText);
        Sleep(30);
    }

    // Показываем баннер указанное время
    Sleep(duration);

    //// Анимация исчезновения
    //for (int alpha = 255; alpha >= 0; alpha -= 5) {
    //    ClearScreen(); // Ваша функция очистки экрана
    //    // Можно добавить fade-out эффект
    //    Sleep(30);
    //}
}

ABC_Object* create_obstacle(ABC_Object** parts, int x, int y, int choice) {
    ABC_Object* p = parts[choice];
    if (p) {
        p->setX(x); p->setY(y);
    }
    return p;
}
Endoskeleton* create_freddy(int x, int y, int choice, int curloc) {
    Endoskeleton* p = nullptr;
    switch (choice) {
    case 0: {
        p = new Endoskeleton(x, y, curloc);
        break;
    }
    case 1: {
        p = new Freddy16(x, y, curloc);
        break;
    }
    case 2: {
        p = new Freddy26(x, y, curloc);
        break;
    }
    case 3: {
        p = new Freddy36(x, y, curloc);
        break;
    }
    case 4: {
        p = new Freddy46(x, y, curloc);
        break;
    }
    case 5: {
        p = new Freddy56(x, y, curloc);
        break;
    }
    case 6: {
        p = new Freddy66(x, y, curloc);
        break;
    }
    default: {
        p = nullptr;
        break;
    }
    }
    return p;
}

void generateRandomCoordinates(int playerX, int playerY, int& rand_x, int& rand_y, int minDistance = 100) {
    const int MAX_ATTEMPTS = 20;
    int attempts = 0;
    srand(time(0));

    do {
        rand_x = (rand() % 1800) + 100;
        rand_y = (rand() % 500) + 100;
        attempts++;
    } while ((abs(rand_x - playerX) < minDistance &&
        abs(rand_y - playerY) < minDistance) &&
        attempts < MAX_ATTEMPTS);
}

// Вспомогательные функции
HDC GetConsoleDC()
{
    HWND hWnd = GetConsoleWindow();
    return GetDC(hWnd);
}

void ReleaseConsoleDC(HDC hdc)
{
    HWND hWnd = GetConsoleWindow();
    ReleaseDC(hWnd, hdc);
}

bool randomBool(double chance) { return (std::rand() % 100) < (chance * 100); }

void level1() {
    DrawMainMenuBanner(hdc, L"Один день с Фредбуром", L"Загрузка уровня...");
    Sleep(3000);
    DrawLevelBanner(hdc, L"Уровень 1 - Соберись!", L"Помоги мне найти все части и стать целым!");
    Sleep(3000);
    DrawStage();

    ABC_Object* parts[] = {
    new Head(0, 0),
    new Body(0, 0),
    new Leg(0, 0),
    new Leg(0, 0),
    new Arm(0, 0),
    new Arm(0, 0)
    };
    LocationFunc locations[] = {
        //DrawStage, 
        DrawMainHall,
        DrawKitchen,
        DrawDiningRoom,
        DrawStorageRoom,
        DrawArcadeRoom,
        DrawBackstage
    };
        

    int choice = 0;
    ABC_Object* pObstacle;
    Endoskeleton* pFreddy = new Endoskeleton(400, 400, 0);

    while (choice < 6) {
        pFreddy->drag(parts,locations,choice, 60);
        choice++;
        pFreddy = create_freddy(pFreddy->getX(), pFreddy->getY(), choice, pFreddy->getlocation());
        if (choice == 6) {
            pFreddy->Show();
            Sleep(3000);
            DrawVictoryBanner(hdc, L"Уровень пройден!", L"Отличная работа! Ты настоящий мастер сборки!");
            Sleep(3000);
        }
    }

    for (int i = 0; i < 6; i++) {
        delete parts[i];
    }
}
void level2() {
    DrawLevelBanner(hdc, L"Уровень 2 - Доберись до пиццерии!", L"Заплутал я, друг, погляди вокруг, вдруг дорогу найдешь и меня проведешь...");
    Sleep(3000);
    // Создаем игру
    Game game(21, 21, 40);
    // Основной игровой цикл
    bool running = true;
    while (running)
    {
        // Рисуем игру
        game.Show();
        while (true)
        {
            if (KEY_DOWN(VK_ESCAPE) & 0x8000)
            {
                running = false;
                break;
            }
            else if (KEY_DOWN(VK_LEFT) & 0x8000)
            {
                game.movePlayer(-1, 0);
                break;
            }
            else if (KEY_DOWN(VK_RIGHT) & 0x8000)
            {
                game.movePlayer(1, 0);
                break;
            }
            else if (KEY_DOWN(VK_UP) & 0x8000)
            {
                game.movePlayer(0, -1);
                break;
            }
            else if (KEY_DOWN(VK_DOWN) & 0x8000)
            {
                game.movePlayer(0, 1);
                break;
            }
            else if (KEY_DOWN(VK_R) & 0x8000)
            {
                game.restart();
                break;
            }
        }

        // Проверяем условия окончания игры
        if (game.isGameOver())
        {
            // Игра окончена
            DrawVictoryBanner(hdc, L"Уровень НЕ пройден!", L"Заплутали мы с тобой, может, нас кто и спасет...");
            Sleep(3000);
            break;
        }
        else if (game.isWin())
        {
            // Победа
            DrawVictoryBanner(hdc, L"Уровень пройден!", L"Спасибо, друг, ты проводник от бога!");
            Sleep(3000);
            break;
        }
    }
    
}

/**********************************************************
*               МЕТОДЫ КЛАССА Location                   *
**********************************************************/

Location::Location(int new_x, int new_y) {
    x = new_x;
    y = new_y;
}
Location::~Location()           {}

int  Location::getX()           { return x; }
int  Location::getY()           { return y; }
void Location::setX(int new_x)  { x = new_x; }
void Location::setY(int new_y)  { y = new_y; }

ABC_Object::ABC_Object(int new_x, int new_y, double new_scale = 1.0) : Location(new_x, new_y) {
    id = -1;
    size_x = 0;
    size_y = 0;
    scale = new_scale;
    visible = true;
}
ABC_Object::~ABC_Object()               {}
int ABC_Object::getID()                 { return id; }
void ABC_Object::setID(int new_id)      { id = new_id; }
int  ABC_Object::getsizeX()             { return size_x; }
int  ABC_Object::getsizeY()             { return size_y; }
void ABC_Object::setsizeX(int new_szX)  { size_x = new_szX; }
void ABC_Object::setsizeY(int new_szY)  { size_y = new_szY; }
bool ABC_Object::isVisible()            { return visible; }
void ABC_Object::setVisible(bool v)     { visible = v; }

// Реализация методов Player
Player::Player(int x, int y, int step) : ABC_Object(x, y) {
    health = 100;
    mazeStep = step;
    hero = new Freddy66(x, y, -1, 0.4);                         // - 1 -no location involved
}
int Player::GetHealth() { return health; };
void Player::SetHealth(int new_health) { health = new_health; };

ABC_Object* Player::getHero() { return hero; };
void Player::setHero(ABC_Object* new_hero) { hero = new_hero; };

//void Player::Show()
//{
//    HBRUSH brush = CreateSolidBrush(RGB(255, 0, 0));
//    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
//
//    // Рисуем рыбу в виде эллипса с хвостом
//    Ellipse(hdc, mazeStep * (x + 0.05),
//        mazeStep * (y + 0.3) + GLOBAL_Y_INDENT,
//        mazeStep * (x + 0.7),
//        mazeStep * (y + 0.7) + GLOBAL_Y_INDENT);
//
//    // Хвост рыбы
//    POINT tail[] = {
//        {mazeStep * (x + 0.7), mazeStep * (y + 0.5) + GLOBAL_Y_INDENT},
//        {mazeStep * (x + 0.9), mazeStep * (y + 0.2) + GLOBAL_Y_INDENT},
//        {mazeStep * (x + 0.9), mazeStep * (y + 0.8) + GLOBAL_Y_INDENT}
//    };
//    Polygon(hdc, tail, 3);
//
//    SelectObject(hdc, oldBrush);
//    DeleteObject(brush);
//}

void Player::Show()
{
    hero->Show();
}

void Player::Hide() {
    hero->Hide();
}

void Player::Move(int dx, int dy, Tile*** maze, int mazeWidth, int mazeHeight)
{
    int newX = x + dx;
    int newY = y + dy;

    // Проверяем, что новые координаты находятся в пределах лабиринта и не стены по краям
    if (newX > 0 && newX < mazeWidth && newY > 0 && newY < mazeHeight)
    {
        // Проверяем, что клетка является полом
        int tileX = newX;
        int tileY = newY;

        if ((((*maze[tileY][tileX]).getID() >= 1000) and ((*maze[tileY][tileX]).getID() < 2000))
            or ((*maze[tileY][tileX]).getID() >= 3000))
        {
            x = newX;
            y = newY;

            // Проверяем ловушки и сокровища
            if ((*maze[tileY][tileX]).getID() == 3000)
            {
                (*maze[tileY][tileX]).setVisible(true);
                health -= 10;
                if (health <= 0) health = 0;
            }
            else if ((*maze[tileY][tileX]).getID() == 3001)
            {
                (*maze[tileY][tileX]).setVisible(true);
                health += 10;
            }
        }
    }
}


// Реализация методов Tile
Tile::Tile(int x, int y) : ABC_Object(x, y) {
    id = 0; 
    visited = false;
} // Нулевой ид перекликается с другими нулевыми
//Tile::~Tile()                         {}
int Tile::GetSize()                     { return size; };
void Tile::SetSize(int new_size)        { size = new_size; };
bool Tile::IsVisited()                  { return visited; }
void Tile::SetVisited(bool isVisited)   { visited = isVisited; }

// Реализация методов Wall
Wall::Wall(int x, int y) : Tile(x, y)   { id = 2000; }

void Wall::Show()
{
    HBRUSH brush = CreateSolidBrush(RGB(0, 0, 255));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    Rectangle(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
    SelectObject(hdc, oldBrush);
    DeleteObject(brush);
}
void Wall::Hide() {}

// Реализация методов Floor
Floor::Floor(int x, int y) : Tile(x, y) { id = 1000; }

void Floor::Show()
{
    HBRUSH brush = CreateSolidBrush(RGB(127, 127, 255));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    Rectangle(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
    SelectObject(hdc, oldBrush);
    DeleteObject(brush);
}
void Floor::Hide() {}

// Реализация методов Exit
Exit::Exit(int x, int y) : Tile(x, y) { id = 1001; }

void Exit::Show()
{
    HBRUSH brush = CreateSolidBrush(RGB(0, 255, 0));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    Rectangle(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
    SelectObject(hdc, oldBrush);
    DeleteObject(brush);
}
void Exit::Hide() {}

// Реализация методов Trap
Trap::Trap(int x, int y, bool visible) : Tile(x, y)
{
    setVisible(visible);
    id = 3000;
}

void Trap::Show()
{
    HBRUSH brush = CreateSolidBrush(RGB(127, 127, 255));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    Rectangle(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
    SelectObject(hdc, oldBrush);
    DeleteObject(brush);

    if (isVisible())
    {
        HBRUSH brush = CreateSolidBrush(RGB(127, 0, 0));
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
        Ellipse(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
        SelectObject(hdc, oldBrush);
        DeleteObject(brush);
    }
}

void Trap::Hide() {}


// Реализация методов Treasure
Treasure::Treasure(int x, int y, bool visible) : Tile(x, y)
{
    setVisible(visible);
    setID(3001);
}

void Treasure::Show()
{
    HBRUSH brush = CreateSolidBrush(RGB(127, 127, 255));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    Rectangle(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
    SelectObject(hdc, oldBrush);
    DeleteObject(brush);

    if (isVisible())
    {
        HBRUSH brush = CreateSolidBrush(RGB(255, 255, 0));
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
        Ellipse(hdc, GetSize() * x, GetSize() * y + GLOBAL_Y_INDENT, GetSize() * (x + 1), GetSize() * (y + 1) + GLOBAL_Y_INDENT);
        SelectObject(hdc, oldBrush);
        DeleteObject(brush);
    }
}

void Treasure::Hide() {}

// Функция для генерации лабиринта алгоритмом Эйлера
Tile*** Game::generateMaze()
{
    maze = new Tile * *[mazeHeight];

    // Инициализируем лабиринт стенами по периметру и полом внутри
    for (int y = 0; y < mazeHeight; y++)
    {
        maze[y] = new Tile * [mazeWidth];

        for (int x = 0; x < mazeWidth; x++)
        {
            // Создаем стены по краям лабиринта и в каждой четной позиции для сетки
            if (x == 0 || y == 0 || x == mazeWidth - 1 || y == mazeHeight - 1 ||
                x % 2 == 0 || y % 2 == 0)
            {
                maze[y][x] = new Wall(x, y);
            }
            else
            {
                maze[y][x] = new Floor(x, y);
            }
            maze[y][x]->SetSize(tileSize);
        }
    }

    // Генерация лабиринта алгоритмом Эйлера
    generateMazeRecursive(1, 1);

    // Случайная генерация сокровищ
    for (int y = 0; y < mazeHeight; y++)
    {
        for (int x = 0; x < mazeWidth; x++)
        {
            if (maze[y][x]->getID() == 1000)
            {
                if (randomBool(GLOBAL_TRASURE_CHANCE))
                {
                    delete maze[y][x];
                    maze[y][x] = new Treasure(x, y);
                    maze[y][x]->SetSize(tileSize);
                }
            }
        }
    }

    // Случайная генерация ловушек
    for (int y = 0; y < mazeHeight; y++)
    {
        for (int x = 0; x < mazeWidth; x++)
        {
            if (maze[y][x]->getID() == 1000)
            {
                if (randomBool(GLOBAL_TRAP_CHANCE))
                {
                    delete maze[y][x];
                    maze[y][x] = new Trap(x, y);
                    maze[y][x]->SetSize(tileSize);
                }
            }
        }
    }

    // Создаем выход в правой стене
    int exitX = mazeWidth - 2; // Смещаем от края на 1 клетку
    int exitY = mazeHeight - 2; // Смещаем от края на 1 клетку

    // Убедимся, что выход находится на четной координате (стене)
    if (exitX % 2 != 0) exitX--;
    if (exitY % 2 != 0) exitY--;

    delete maze[exitY][exitX];
    maze[exitY][exitX] = new Exit(exitX, exitY);
    maze[exitY][exitX]->SetSize(tileSize);

    return maze;
}

void Game::generateMazeRecursive(int x, int y)
{
    // Помечаем текущую клетку как посещенную
    maze[y][x]->SetVisited(true);

    // Направления: вверх, вправо, вниз, влево
    int directions[4][2] = { {0, -2}, {2, 0}, {0, 2}, {-2, 0} };

    // Перемешиваем направления для случайности
    for (int i = 0; i < 4; i++)
    {
        int randomIndex = rand() % 4;

        // Обмен значений двух массивов directions[i] и directions[randomIndex]
        int temp0 = directions[i][0];
        int temp1 = directions[i][1];

        directions[i][0] = directions[randomIndex][0];
        directions[i][1] = directions[randomIndex][1];

        directions[randomIndex][0] = temp0;
        directions[randomIndex][1] = temp1;

        //std::swap(directions[i], directions[randomIndex]);
    }

    // Проходим по всем направлениям
    for (int i = 0; i < 4; i++)
    {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        // Проверяем, находится ли новая позиция в пределах лабиринта
        if (newX > 0 && newX < mazeWidth - 1 && newY > 0 && newY < mazeHeight - 1)
        {
            // Если клетка не посещена
            if (!maze[newY][newX]->IsVisited())
            {
                // Убираем стену между текущей и новой клеткой
                int wallX = x + directions[i][0] / 2;
                int wallY = y + directions[i][1] / 2;

                delete maze[wallY][wallX];
                maze[wallY][wallX] = new Floor(wallX, wallY);
                maze[wallY][wallX]->SetSize(tileSize);

                // Рекурсивно продолжаем генерацию
                generateMazeRecursive(newX, newY);
            }
        }
    }
}

// Реализация методов Game
Game::Game(int width, int height, int size) : mazeWidth(width), mazeHeight(height), tileSize(size),
gameOver(false), win(false)
{
    maze = generateMaze();
    player = new Player(10, 10, tileSize); // Начальная позиция игрока (если не нашлась другая)

    bool optimalPositionFound = false;
    for (int y = 0; y < mazeHeight; y++)
    {
        for (int x = 0; x < mazeWidth; x++)
        {
            if (maze[y][x]->getID() == 1000)
            {
                // Начальная позиция игрока - левый верхний угол
                player->setX(x);
                player->setY(y);
                std::cout << player->getX() << " " << player->getY();
                optimalPositionFound = true;
            }
            if (optimalPositionFound) { return; }
        }
        if (optimalPositionFound) { return; }
    }
}

Game::~Game()
{
    delete player;
    for (int i = 0; i < mazeHeight; i++)
    {
        delete[] maze[i];
    }
    delete[] maze;
}

void Game::Show()
{
    // Очищаем экран
    /*system("cls");*/

    /*HBRUSH clearBrush = CreateSolidBrush(RGB(255, 255, 255));
    RECT consoleRect;
    GetClientRect(GetConsoleWindow(), &consoleRect);
    FillRect(hdc, &consoleRect, clearBrush);
    DeleteObject(clearBrush);*/

    // Рисуем лабиринт
    for (int y = 0; y < mazeHeight; y++)
    {
        for (int x = 0; x < mazeWidth; x++)
        {
            maze[y][x]->Show();
            //std::cout << maze[y][x]->GetID() << " ";
            //std::cout << maze[y][x]->GetX() << " " << maze[y][x]->GetY() << "; ";
            //std::cout << maze[y][x]->GetSize() << " ";
        }
        //std::cout << "\n";
    }

    // Рисуем игрока
    player->Show();
    //std::cout << player->GetHealth() << " " << maze[1][1]->GetID();
}

void Game::movePlayer(int dx, int dy)
{
    if (!gameOver and !win)
    {
        player->Move(dx, dy, maze, mazeWidth, mazeHeight);

        // Проверяем условия окончания игры
        int playerTileX = player->getX();
        int playerTileY = player->getY();

        if (maze[playerTileY][playerTileX]->getID() == 1001) { win = true; }
        if (player->GetHealth() <= 0) { gameOver = true; }
    }
}

void Game::restart()
{
    gameOver = false;
    win = false;

    // Перегенерируем лабиринт
    for (int i = 0; i < mazeHeight; i++)
    {
        delete[] maze[i];
    }
    delete[] maze;

    maze = generateMaze();

    // Сбрасываем позицию игрока
    player->setX(10);
    player->setY(10);
}

bool Game::isGameOver() { return gameOver; }
bool Game::isWin() { return win; }

/**********************************************************
*               МЕТОДЫ КЛАССА Endoskeleton               *
**********************************************************/

Endoskeleton::Endoskeleton(int new_x, int new_y, int cur_loc, double new_scale) : ABC_Object(new_x, new_y, new_scale) {
    id = 0;
    core_height = 400 * scale;
    core_width = 160 * scale;
    size_x = core_width;
    size_y = core_height;
    screenX = new_x;
    currentLocation = cur_loc;
}
Endoskeleton::~Endoskeleton() {}

int Endoskeleton::getlocation() { return currentLocation; }

void Endoskeleton::core(int x0, int y0, COLORREF clr) {
    HPEN pen = CreatePen(PS_SOLID, 3, clr);
    HBRUSH brush = CreateSolidBrush(clr);
    SelectObject(hdc, pen);

    MoveToEx(hdc, x - core_width / 2, y, NULL);
    LineTo(hdc, x + core_width / 2, y);

    MoveToEx(hdc, x - core_width / 2, y + core_height / 3, NULL);
    LineTo(hdc, x + core_width / 2, y + core_height / 3);

    MoveToEx(hdc, x - core_width / 2, y + core_height / 3, NULL);
    LineTo(hdc, x - core_width / 2, y + 2 * core_height / 3);

    MoveToEx(hdc, x + core_width / 2, y + core_height / 3, NULL);
    LineTo(hdc, x + core_width / 2, y + 2 * core_height / 3);

    MoveToEx(hdc, x, y - core_height / 3, NULL);
    LineTo(hdc, x, y + core_height / 3);

    SelectObject(hdc, brush);
    Ellipse(hdc, x - core_height / 6, y - core_height / 2, x + core_height / 6, y - core_height / 6);

    DeleteObject(pen);
    DeleteObject(brush);
}

void Endoskeleton::head(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {}
void Endoskeleton::arm(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {}
void Endoskeleton::body(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {}
void Endoskeleton::leg(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {}

void Endoskeleton::Show() {
    core(x, y, BORDER_COLOR);
}
void Endoskeleton::Hide() {
    core(x, y, BACKGROUND_COLOR);
}

void Endoskeleton::moveTo(int new_x, int new_y) {
    Hide();
    setX(new_x);
    setY(new_y);
    Show();
}

bool Endoskeleton::drag(ABC_Object** parts, void (*LocationFunc[])(), int choice, int step) {
    ABC_Object* pObstacle = nullptr;
    const int LOCATION_WIDTH = 1900;
    const int LOCATION_COUNT = 6;
    const int LEFT_BOUNDARY = 50;
    const int RIGHT_BOUNDARY = 1850;


    int rand_x = 0;
    int rand_y = 0;

    generateRandomCoordinates(getX(), getY(), rand_x, rand_y);

    while (1) {
        // Перерисовываем всю локацию
        LocationFunc[currentLocation]();

        // Создаем препятствие только если оно нужно
        if (choice == currentLocation) {
            pObstacle = create_obstacle(parts, rand_x, rand_y, currentLocation);
            if (pObstacle) pObstacle->Show();
        }
        else {
            pObstacle = nullptr;        //Обнуляем указатель препятствия в зоне, где препятствия не должно быть
        }

        Hide();

        // Обработка управления
        if (KEY_DOWN(VK_ESCAPE)) {
            if (pObstacle) delete pObstacle;
            return false;
        }
        else if (KEY_DOWN(VK_LEFT))  x = x - step;
        else if (KEY_DOWN(VK_RIGHT)) x = x + step;
        else if (KEY_DOWN(VK_UP))    y = y - step;
        else if (KEY_DOWN(VK_DOWN))  y = y + step;

        // Проверка границ локации
        checkLocationBounds(LocationFunc, currentLocation, LEFT_BOUNDARY, RIGHT_BOUNDARY);

        moveTo(x, y);

        if (pObstacle && hasCollisionWith(pObstacle)) {
            cout << "Found part in location " << currentLocation << "!\n";
            delete pObstacle;
            parts[choice] = NULL;
            pObstacle = nullptr;
            // Перерисовываем локацию без препятствия
            LocationFunc[currentLocation]();
            Show();
            return true;
        }

        Sleep(100);
    }

    if (pObstacle) delete pObstacle;
    return false;
}

void Endoskeleton::checkLocationBounds(void (*LocationFunc[])(), int& currentLocation, int leftBound, int rightBound) {
    int oldLocation = currentLocation;

    if (x < leftBound) {
        // Переход к предыдущей локации
        currentLocation = (currentLocation - 1 + 6) % 6;
        x = rightBound - 50; // Появляемся не совсем у границы
        LocationFunc[currentLocation]();
        cout << "→ Location: " << currentLocation << endl;
    }
    else if (x > rightBound) {
        // Переход к следующей локации
        currentLocation = (currentLocation + 1) % 6;
        x = leftBound + 50; // Появляемся не совсем у границы
        LocationFunc[currentLocation]();
        cout << "→ Location: " << currentLocation << endl;
    }
}

bool Endoskeleton::hasCollisionWith(ABC_Object* obstacle) {
    if (!obstacle) return false;
    int obstacle_x = obstacle->getX(), obstacle_y = obstacle->getY(),
        size_x = obstacle->getsizeX(), size_y = obstacle->getsizeY();
    int x1 = x - core_width / 2,
        x2 = x + core_width / 2,
        y1 = y - core_height / 2,
        y2 = y + core_height / 2;

    if ((((obstacle_x - size_x / 2 >= x1) && (obstacle_x - size_x / 2 <= x2)) &&
        ((obstacle_y - size_y / 2 >= y1) && (obstacle_y - size_y / 2 <= y2)))
        ||
        (((obstacle_x - size_x / 2 >= x1) && (obstacle_x - size_x / 2 <= x2)) &&
            ((obstacle_y + size_y / 2 >= y1) && (obstacle_y + size_y / 2 <= y2)))
        ||
        (((obstacle_x + size_x / 2 >= x1) && (obstacle_x + size_x / 2 <= x2)) &&
            ((obstacle_y - size_y / 2 >= y1) && (obstacle_y - size_y / 2 <= y2)))
        ||
        (((obstacle_x + size_x / 2 >= x1) && (obstacle_x + size_x / 2 <= x2)) &&
            ((obstacle_y + size_y / 2 >= y1) && (obstacle_y + size_y / 2 <= y2)))
        )
        return true;
    else
        return false;
}

Freddy16::Freddy16(int new_x, int new_y, int cur_loc, double new_scale) : Endoskeleton(new_x, new_y, cur_loc, new_scale) {
    id = 1;
}
Freddy16::~Freddy16() {}

void Freddy16::head(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {
    HPEN pen = CreatePen(PS_SOLID, 2, border_clr);
    HBRUSH brush = CreateSolidBrush(fill_clr);
    HGDIOBJ instruments[] = { brush, pen };

    int face_diameter = 150 * scale;
    int ear_diameter = face_diameter / 3;
    int eye_diameter = face_diameter / 6;
    int jaw_width = face_diameter + 20;
    int jaw_height = face_diameter / 2;
    int hat_height = 60;
    int hat_width = face_diameter / 2;

    for (int i = 0; i < 2; i++) {
        SelectObject(hdc, instruments[i]);
        Ellipse(hdc, x0 - face_diameter / 2, y0 - face_diameter / 2, x0 + face_diameter / 2, y0 + face_diameter / 2);
        Ellipse(hdc, x0 - jaw_width / 2, y0 + face_diameter / 6, x0 + jaw_width / 2, y0 + face_diameter / 2);
        Ellipse(hdc, x0 - eye_diameter - face_diameter / 10, y0 - eye_diameter, x0 - face_diameter / 10, y0);
        Ellipse(hdc, x0 + face_diameter / 10, y0 - eye_diameter, x0 + eye_diameter + face_diameter / 10, y0);
        Ellipse(hdc, x0 - ear_diameter - face_diameter / 2 + face_diameter / 7, y0 - face_diameter / 2, x0 - face_diameter / 2 + face_diameter / 7, y0 - face_diameter / 4);
        Ellipse(hdc, x0 + face_diameter / 2 - face_diameter / 7, y0 - face_diameter / 4, x0 + face_diameter / 2 + ear_diameter - face_diameter / 7, y0 - face_diameter / 2);
        Rectangle(hdc, x0 - hat_width / 2, y0 - face_diameter / 2 - hat_height / 6, x0 + hat_width / 2, y0 - face_diameter / 2 + hat_height / 6);
        Rectangle(hdc, x0 - hat_width / 3, y0 - face_diameter / 2 - 5 * hat_height / 6, x0 + hat_width / 3, y0 - face_diameter / 2 - hat_height / 6);
    }
    DeleteObject(pen);
    DeleteObject(brush);
}

void Freddy16::Show() {
    core(x, y, BORDER_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy16::Hide() {
    core(x, y, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Freddy26::Freddy26(int new_x, int new_y, int cur_loc, double new_scale) : Freddy16(new_x, new_y, cur_loc, new_scale) {
    id = 2;
}
Freddy26::~Freddy26() {}

void Freddy26::body(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {
    HPEN pen = CreatePen(PS_SOLID, 2, border_clr);
    HBRUSH brush = CreateSolidBrush(fill_clr);
    HGDIOBJ instruments[] = { brush, pen };

    int body_height = 200 * scale;
    int body_width = 180 * scale;
    int pelvis_height = body_height / 4;
    int pelvis_width = body_width;

    POINT pivots[3];
    pivots[0] = { x0 - body_width / 2, y0 + body_height / 2 - pelvis_height / 2 };
    pivots[1] = { x0, y0 + body_height / 2 + pelvis_height / 2 };
    pivots[2] = { x0 + body_width / 2, y0 + body_height / 2 - pelvis_height / 2 };

    for (int i = 0; i < 2; i++) {
        SelectObject(hdc, instruments[i]);
        Ellipse(hdc, x0 - body_width / 2, y0 - body_height / 2, x0 + body_width / 2, y0 + body_height / 2);
        Polygon(hdc, pivots, 3);
    }
    DeleteObject(pen);
    DeleteObject(brush);
}

void Freddy26::Show() {
    core(x, y, BORDER_COLOR);
    body(x, y, BORDER_COLOR, FILL_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy26::Hide() {
    core(x, y, BACKGROUND_COLOR);
    body(x, y, BACKGROUND_COLOR, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Freddy36::Freddy36(int new_x, int new_y, int cur_loc, double new_scale) : Freddy26(new_x, new_y, cur_loc, new_scale) {
    id = 3;
}
Freddy36::~Freddy36() {}

void Freddy36::leg(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {
    HPEN pen = CreatePen(PS_SOLID, 2, border_clr);
    HBRUSH brush = CreateSolidBrush(fill_clr);
    HGDIOBJ instruments[] = { brush, pen }; // Набор инструментов для рисования - перо и кисть

    // Параметры для компонентов ноги

    int knee_height = (core_height * scale / 15);     // высота колена
    int knee_width = (core_width * scale / 3);                   // ширина колена

    int thigh_height = knee_height * 4;     // высота бедра (и голени)
    int thigh_width = knee_width;           // ширина бедра (и голени)

    int paw_height = knee_height + 20;           // высота лапы
    int paw_width = knee_width + 40;        // ширина лапы

    // Структура ноги - бедро + колено + голень + лапа + когти
    for (int i = 0; i < 2; i++) {
        // Выбор между контурингом и заливкой
        SelectObject(hdc, instruments[i]);
        // Рисуем бедро
        Ellipse(hdc, x0 - thigh_width / 2, y0 - thigh_height, x0 + thigh_width / 2, y0);
        // Рисуем голень
        Ellipse(hdc, x0 - thigh_width / 2, y0, x0 + thigh_width / 2, y0 + thigh_height);
        // Рисуем колено
        Ellipse(hdc, x0 - knee_width / 2, y0 - knee_height / 2, x0 + knee_width / 2, y0 + knee_height / 2);
        // Рисуем лапу с пальцами
        Ellipse(hdc, x0 - paw_width / 2, y0 + thigh_height - paw_height / 2, x0 + paw_width / 2, y0 + thigh_height + paw_height / 2);
        Rectangle(hdc, x0 - paw_width / 2, y0 + thigh_height, x0 + paw_width / 2, y0 + thigh_height + paw_height);
        Rectangle(hdc, x0 - paw_width / 6, y0 + thigh_height, x0 + paw_width / 6, y0 + thigh_height + paw_height);
    }
}

void Freddy36::Show() {
    core(x, y, BORDER_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    body(x, y, BORDER_COLOR, FILL_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy36::Hide() {
    core(x, y, BACKGROUND_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    body(x, y, BACKGROUND_COLOR, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Freddy46::Freddy46(int new_x, int new_y, int cur_loc, double new_scale) : Freddy36(new_x, new_y, cur_loc, new_scale) {
    id = 4;
}
Freddy46::~Freddy46() {}

void Freddy46::Show() {
    core(x, y, BORDER_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    body(x, y, BORDER_COLOR, FILL_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy46::Hide() {
    core(x, y, BACKGROUND_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    body(x, y, BACKGROUND_COLOR, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Freddy56::Freddy56(int new_x, int new_y, int cur_loc, double new_scale) : Freddy46(new_x, new_y, cur_loc, new_scale) {
    id = 5;
}
Freddy56::~Freddy56() {}

void Freddy56::arm(int x0, int y0, COLORREF border_clr, COLORREF fill_clr) {

    HPEN pen = CreatePen(PS_SOLID, 2, border_clr);
    HBRUSH brush = CreateSolidBrush(fill_clr);
    HGDIOBJ instruments[] = { brush, pen }; // Набор инструментов для рисования - перо и кисть

    // Параметры для компонентов ноги

    int knee_height = core_height * scale / 15;  
    int knee_width = core_width * scale / 3;         

    int thigh_height = knee_height * 4;     // высота бедра (и голени)
    int thigh_width = knee_width;           // ширина бедра (и голени)

    int paw_height = knee_height + 20;           // высота лапы
    int paw_width = knee_width;        // ширина лапы

    // Структура ноги - бедро + колено + голень + лапа + когти
    for (int i = 0; i < 2; i++) {
        // Выбор между контурингом и заливкой
        SelectObject(hdc, instruments[i]);
        // Рисуем голень
        Ellipse(hdc, x0 - thigh_width / 2, y0, x0 + thigh_width / 2, y0 + thigh_height);
        // Рисуем лапу с пальцами
        Ellipse(hdc, x0 - paw_width / 2, y0 + thigh_height - paw_height / 2, x0 + paw_width / 2, y0 + thigh_height + paw_height / 2);
        Rectangle(hdc, x0 - paw_width / 2, y0 + thigh_height, x0 + paw_width / 2, y0 + thigh_height + paw_height);
        Rectangle(hdc, x0 - paw_width / 6, y0 + thigh_height, x0 + paw_width / 6, y0 + thigh_height + paw_height);
    }
}


void Freddy56::Show() {
    core(x, y, BORDER_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    body(x, y, BORDER_COLOR, FILL_COLOR);
    arm(x + core_width / 2, y - core_height / 6, BORDER_COLOR, FILL_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy56::Hide() {
    core(x, y, BACKGROUND_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    body(x, y, BACKGROUND_COLOR, BACKGROUND_COLOR);
    arm(x + core_width / 2, y - core_height / 6, BACKGROUND_COLOR, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Freddy66::Freddy66(int new_x, int new_y, int cur_loc, double new_scale) : Freddy56(new_x, new_y, cur_loc, new_scale) {
    id = 6;
}
Freddy66::~Freddy66() {}

void Freddy66::Show() {
    core(x, y, BORDER_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BORDER_COLOR, FILL_COLOR);
    body(x, y, BORDER_COLOR, FILL_COLOR);
    arm(x - core_width / 2, y - core_height / 6, BORDER_COLOR, FILL_COLOR);
    arm(x + core_width / 2, y - core_height / 6, BORDER_COLOR, FILL_COLOR);
    head(x, y - core_height / 3, BORDER_COLOR, FILL_COLOR);
}
void Freddy66::Hide() {
    core(x, y, BACKGROUND_COLOR);
    leg(x - core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    leg(x + core_width / 2, y + core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
    body(x, y, BACKGROUND_COLOR, BACKGROUND_COLOR);
    arm(x - core_width / 2, y - core_height / 6, BACKGROUND_COLOR, BACKGROUND_COLOR);
    arm(x + core_width / 2, y - core_height / 6, BACKGROUND_COLOR, BACKGROUND_COLOR);
    head(x, y - core_height / 3, BACKGROUND_COLOR, BACKGROUND_COLOR);
}

Head::Head(int new_x, int new_y) : ABC_Object(new_x, new_y) {
    id = 1;
}
Head::~Head() {}

void Head::Show() {
    HPEN pen = CreatePen(PS_SOLID, 2, BORDER_COLOR);
    HBRUSH brush = CreateSolidBrush(FILL_COLOR);
    HGDIOBJ instruments[] = { brush, pen };

    int face_diameter = 100;
    int ear_diameter = face_diameter / 3;
    int eye_diameter = face_diameter / 6;
    int jaw_width = face_diameter + 20;
    int jaw_height = face_diameter / 2;
    int hat_height = 30;
    int hat_width = face_diameter / 2;

    setsizeX(hat_height + face_diameter);
    setsizeY(jaw_width);

    for (int i = 0; i < 2; i++) {
        SelectObject(hdc, instruments[i]);
        Ellipse(hdc, x - face_diameter / 2, y - face_diameter / 2, x + face_diameter / 2, y + face_diameter / 2);
        Ellipse(hdc, x - jaw_width / 2, y + face_diameter / 6, x + jaw_width / 2, y + face_diameter / 2);
        Ellipse(hdc, x - eye_diameter - face_diameter / 10, y - eye_diameter, x - face_diameter / 10, y);
        Ellipse(hdc, x + face_diameter / 10, y - eye_diameter, x + eye_diameter + face_diameter / 10, y);
        Ellipse(hdc, x - ear_diameter - face_diameter / 2 + face_diameter / 7, y - face_diameter / 2, x - face_diameter / 2 + face_diameter / 7, y - face_diameter / 4);
        Ellipse(hdc, x + face_diameter / 2 - face_diameter / 7, y - face_diameter / 4, x + face_diameter / 2 + ear_diameter - face_diameter / 7, y - face_diameter / 2);
        Rectangle(hdc, x - hat_width / 2, y - face_diameter / 2 - hat_height / 6, x + hat_width / 2, y - face_diameter / 2 + hat_height / 6);
        Rectangle(hdc, x - hat_width / 3, y - face_diameter / 2 - 5 * hat_height / 6, x + hat_width / 3, y - face_diameter / 2 - hat_height / 6);
    }
    DeleteObject(pen);
    DeleteObject(brush);
}

void Head::Hide() {
    HPEN hPen = CreatePen(PS_SOLID, 1, BACKGROUND_COLOR);
    HBRUSH hBrush = CreateSolidBrush(BACKGROUND_COLOR);
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
    Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}

Arm::Arm(int new_x, int new_y) : ABC_Object(new_x, new_y) { id = 2; }
Arm::~Arm() {}

void Arm::Show() {
    HPEN pen = CreatePen(PS_SOLID, 2, BORDER_COLOR);
    HBRUSH brush = CreateSolidBrush(FILL_COLOR);
    SelectObject(hdc, pen); SelectObject(hdc, brush);

    int thigh_height = 80; int thigh_width = 40;
    int paw_height = 40; int paw_width = 40;

    setsizeX(thigh_width);
    setsizeY(thigh_height + paw_height);

    Ellipse(hdc, x - thigh_width / 2, y, x + thigh_width / 2, y + thigh_height);
    Ellipse(hdc, x - paw_width / 2, y + thigh_height - paw_height / 2, x + paw_width / 2, y + thigh_height + paw_height / 2);
    Rectangle(hdc, x - paw_width / 2, y + thigh_height, x + paw_width / 2, y + thigh_height + paw_height);
    Rectangle(hdc, x - paw_width / 6, y + thigh_height, x + paw_width / 6, y + thigh_height + paw_height);

    setsizeX(paw_width); setsizeY(thigh_height + paw_height);

    DeleteObject(pen); DeleteObject(brush);
}

void Arm::Hide() {
	HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	SelectObject(hdc, hPen);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hPen);

	HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
	SelectObject(hdc, hBrush);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hBrush);


}

Body::Body(int new_x, int new_y) : ABC_Object(new_x, new_y) {
	id = 3;
}
Body::~Body() {}

void Body::Show() {
	HPEN pen = CreatePen(PS_SOLID, 2, BORDER_COLOR);
	HBRUSH brush = CreateSolidBrush(RGB(139, 69, 19));
	HGDIOBJ instruments[] = { brush, pen }; // Набор инструментов для рисования - перо и кисть

	// Тело состоит из основы и таза (треугольник)

	int body_height = 150;                   // высота тела
	int body_width =135;                   // ширина тела

	int pelvis_height = body_height / 4;     // высота таза
	int pelvis_width = body_width;           // ширина таза

    setsizeX(body_width);
    setsizeY(body_height + pelvis_height);

	POINT pivots[3];
	pivots[0] = { x - body_width / 2, y + body_height / 2 - pelvis_height / 2 };
	pivots[1] = { x, y + body_height / 2 + pelvis_height / 2 };
	pivots[2] = { x + body_width / 2, y + body_height / 2 - pelvis_height / 2 };

	for (int i = 0; i < 2; i++) {
		// Выбор между контурингом и заливкой
		SelectObject(hdc, instruments[i]);
		// Рисуем основу
		Ellipse(hdc, x - body_width / 2, y - body_height / 2, x + body_width / 2, y + body_height / 2);
		// Рисуем таз
		Polygon(hdc, pivots, 3);
	}
}
void Body::Hide() {
	HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	SelectObject(hdc, hPen);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hPen);

	HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
	SelectObject(hdc, hBrush);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hBrush);

}

Leg::Leg(int new_x, int new_y) : ABC_Object(new_x, new_y) {
	id = 4;
}
Leg::~Leg() {}

void Leg::Show() {
	HPEN pen = CreatePen(PS_SOLID, 2, BORDER_COLOR);
	HBRUSH brush = CreateSolidBrush(FILL_COLOR);
	HGDIOBJ instruments[] = { brush, pen }; // Набор инструментов для рисования - перо и кисть

	// Параметры для компонентов ноги

	int knee_height = 10;     // высота колена
	int knee_width = 40;                   // ширина колена

	int thigh_height = knee_height * 4;     // высота бедра (и голени)
	int thigh_width = knee_width;           // ширина бедра (и голени)

	int paw_height = knee_height + 20;           // высота лапы
	int paw_width = knee_width + 40;        // ширина лапы

    setsizeX(paw_width);
    setsizeY(thigh_height + knee_height + paw_height);

	// Структура ноги - бедро + колено + голень + лапа + когти
	for (int i = 0; i < 2; i++) {
		// Выбор между контурингом и заливкой
		SelectObject(hdc, instruments[i]);
		// Рисуем бедро
		Ellipse(hdc, x - thigh_width / 2, y - thigh_height, x + thigh_width / 2, y);
		// Рисуем голень
		Ellipse(hdc, x - thigh_width / 2, y, x + thigh_width / 2, y + thigh_height);
		// Рисуем колено
		Ellipse(hdc, x - knee_width / 2, y - knee_height / 2, x + knee_width / 2, y + knee_height / 2);
		// Рисуем лапу с пальцами
		Ellipse(hdc, x - paw_width / 2, y + thigh_height - paw_height / 2, x + paw_width / 2, y + thigh_height + paw_height / 2);
		Rectangle(hdc, x - paw_width / 2, y + thigh_height, x + paw_width / 2, y + thigh_height + paw_height);
		Rectangle(hdc, x - paw_width / 6, y + thigh_height, x + paw_width / 6, y + thigh_height + paw_height);
	}
}
void Leg::Hide() {
	HPEN hPen = CreatePen(PS_SOLID, 1, BACKGROUND_COLOR);
	SelectObject(hdc, hPen);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hPen);

	HBRUSH hBrush = CreateSolidBrush(BACKGROUND_COLOR);
	SelectObject(hdc, hBrush);
	Rectangle(hdc, x - size_x / 2, y - size_y / 2, x + size_x / 2, y + size_y / 2);
	DeleteObject(hBrush);

}