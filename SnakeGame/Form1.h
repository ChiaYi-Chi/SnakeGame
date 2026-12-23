#pragma once
/**
 * @file Form1.h
 * @brief Main window (HMI): timer, keyboard input, drawing
 *
 * Same structure as cpptank:
 * - timer1_Tick      -> game main loop (Timer interrupt)
 * - ProcessCmdKey    -> keyboard events (External interrupt)
 * - plot_HMI()       -> drawing
 * All game rules live in SnakeGame::GameManager; this file only handles input and display.
 */
#include "data_format.h"
#include "game_manager.h"

namespace CppCLRWinFormsProject {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    /**
     * @brief Main window
     */
    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void)
        {
            // Game object: native C++ class created with a pointer + new (L8 Pointer)
            game = new SnakeGame::GameManager();
            system_counter = 0;

            InitializeComponent();
            InitializeDrawingTools();

            canvas = gcnew Bitmap(this->ClientSize.Width, this->ClientSize.Height);
            clock = gcnew System::Diagnostics::Stopwatch();
            clock->Start();
            timer1->Interval = game->getTimerInterval();
            timer1->Enabled = true;
        }

    protected:
        ~Form1()
        {
            if (components)
            {
                delete components;
            }
            if (game != nullptr)
            {
                delete game;   // the destructor saves the high scores
                game = nullptr;
            }
        }

    private:
        // ---------------- form components ----------------
        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Timer^ timer1;

        // ---------------- game data ----------------
        SnakeGame::GameManager* game;   ///< game controller (outermost level of the composition)
        int system_counter;             ///< number of timer ticks (same as cpptank)
        System::Diagnostics::Stopwatch^ clock;   ///< real time between ticks (Time Attack clock)

        // ---------------- drawing tools ----------------
        Bitmap^ canvas;                 ///< draw here first, then copy to the window at once -> no flicker
        SolidBrush^ brushBoard;
        SolidBrush^ brushSnakeHead;
        SolidBrush^ brushSnakeBody;
        SolidBrush^ brushFood;
        SolidBrush^ brushBonus;
        SolidBrush^ brushObstacle;
        SolidBrush^ brushText;
        SolidBrush^ brushDim;
        SolidBrush^ brushOverlay;
        SolidBrush^ brushMenuBack;
        SolidBrush^ brushEye;
        SolidBrush^ brushBossHead;
        SolidBrush^ brushBossBody;
        array<SolidBrush^>^ brushItem;      ///< one color per item type (index = SnakeGame::ItemType)
        array<String^>^ itemLetter;         ///< letter drawn on each item
        System::Drawing::Font^ fontItem;    ///< letter on an item
        Pen^ penGrid;
        Pen^ penBorder;
        System::Drawing::Font^ fontTitle;   ///< "SNAKE" in the info panel
        System::Drawing::Font^ fontHud;     ///< info panel values
        System::Drawing::Font^ fontSmall;   ///< key help, notes
        System::Drawing::Font^ fontBig;     ///< big message on the board
        System::Drawing::Font^ fontSub;     ///< second line of a message
        System::Drawing::Font^ fontMenu;    ///< mode names in the start menu

#pragma region Windows Form Designer generated code
        /// <summary>
        /// Create form components (hand-written, no designer needed)
        /// </summary>
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
            this->SuspendLayout();
            //
            // timer1
            //
            this->timer1->Interval = 150;
            this->timer1->Tick += gcnew System::EventHandler(this, &Form1::timer1_Tick);
            //
            // Form1
            //
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
            this->ClientSize = System::Drawing::Size(1090, 580);   // width = HUD_X(830) + 260, height = 10*2 + 28 cells * 20 px
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->DoubleBuffered = true;
            this->Name = L"Form1";
            this->Text = L"Snake Game";
            this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::Form1_Paint);
            this->ResumeLayout(false);
        }
#pragma endregion

        /// Create pens, brushes and fonts once (no gcnew every tick)
        void InitializeDrawingTools(void)
        {
            brushBoard = gcnew SolidBrush(Color::FromArgb(24, 28, 34));
            brushSnakeHead = gcnew SolidBrush(Color::FromArgb(46, 160, 67));
            brushSnakeBody = gcnew SolidBrush(Color::FromArgb(86, 211, 100));
            brushFood = gcnew SolidBrush(Color::FromArgb(248, 81, 73));
            brushBonus = gcnew SolidBrush(Color::Gold);
            brushObstacle = gcnew SolidBrush(Color::FromArgb(139, 148, 158));
            brushText = gcnew SolidBrush(Color::FromArgb(230, 237, 243));
            brushDim = gcnew SolidBrush(Color::FromArgb(150, 160, 170));
            brushOverlay = gcnew SolidBrush(Color::FromArgb(170, 0, 0, 0));
            brushMenuBack = gcnew SolidBrush(Color::FromArgb(225, 13, 17, 23));
            brushEye = gcnew SolidBrush(Color::Black);
            brushBossHead = gcnew SolidBrush(Color::FromArgb(219, 109, 40));
            brushBossBody = gcnew SolidBrush(Color::FromArgb(255, 166, 87));

            brushItem = gcnew array<SolidBrush^>(SnakeGame::ITEM_TYPE_COUNT);
            brushItem[SnakeGame::ITEM_GOLDEN] = gcnew SolidBrush(Color::Gold);
            brushItem[SnakeGame::ITEM_SLOW] = gcnew SolidBrush(Color::FromArgb(88, 166, 255));
            brushItem[SnakeGame::ITEM_SHRINK] = gcnew SolidBrush(Color::FromArgb(57, 255, 170));
            brushItem[SnakeGame::ITEM_POISON] = gcnew SolidBrush(Color::FromArgb(188, 120, 255));
            itemLetter = gcnew array<String^>(SnakeGame::ITEM_TYPE_COUNT);
            itemLetter[SnakeGame::ITEM_GOLDEN] = L"G";
            itemLetter[SnakeGame::ITEM_SLOW] = L"S";
            itemLetter[SnakeGame::ITEM_SHRINK] = L"-";
            itemLetter[SnakeGame::ITEM_POISON] = L"P";
            penGrid = gcnew Pen(Color::FromArgb(36, 41, 48), 1);
            penBorder = gcnew Pen(Color::FromArgb(139, 148, 158), 2);
            fontTitle = gcnew System::Drawing::Font(L"Consolas", 26, FontStyle::Bold);
            fontHud = gcnew System::Drawing::Font(L"Consolas", 16);
            fontSmall = gcnew System::Drawing::Font(L"Consolas", 12);
            fontBig = gcnew System::Drawing::Font(L"Consolas", 40, FontStyle::Bold);
            fontSub = gcnew System::Drawing::Font(L"Consolas", 17);
            fontMenu = gcnew System::Drawing::Font(L"Consolas", 22, FontStyle::Bold);
            fontItem = gcnew System::Drawing::Font(L"Consolas", 9, FontStyle::Bold);
        }

        // =================================================================
        // Timer interrupt: game main loop
        // =================================================================
        System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e)
        {
            int ms = (int)clock->ElapsedMilliseconds;   // real time since the last tick
            clock->Restart();
            if (ms > 500) ms = 500;                      // e.g. window was being dragged

            game->tickClock(ms);                           // Time Attack clock
            game->update();                                // move + collision + score
            timer1->Interval = game->getTimerInterval();   // higher level = faster
            redraw();
            system_counter++;
        }

        System::Void Form1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
        {
            plot_HMI(e->Graphics);   // redraw when the window is uncovered
        }

        void redraw(void)
        {
            Graphics^ e1 = this->CreateGraphics();
            plot_HMI(e1);
            delete e1;
        }

        // =================================================================
        // External interrupt: keyboard
        // ProcessCmdKey instead of KeyDown, so other controls cannot steal the arrow keys
        // =================================================================
    protected:
        virtual bool ProcessCmdKey(System::Windows::Forms::Message% msg, Keys keyData) override
        {
            bool handled = true;
            SnakeGame::GameState st = game->getState();

            // ----- typing a name: only Enter / Esc / Backspace here, letters go to OnKeyPress -----
            if (st == SnakeGame::STATE_NAMEENTRY)
            {
                if (keyData == Keys::Enter)       game->nameConfirm();
                else if (keyData == Keys::Escape) game->nameSkip();
                else if (keyData == Keys::Back)   game->nameBackspace();
                else return Form::ProcessCmdKey(msg, keyData);
                redraw();
                return true;
            }

            switch (keyData)
            {
                // ----- movement (moves the cursor in the menu) -----
            case Keys::Up:
            case Keys::W:     game->changeDirection(SnakeGame::DIR_UP); break;
            case Keys::Down:
            case Keys::S:     game->changeDirection(SnakeGame::DIR_DOWN); break;
            case Keys::Left:
            case Keys::A:     game->changeDirection(SnakeGame::DIR_LEFT); break;
            case Keys::Right:
            case Keys::D:     game->changeDirection(SnakeGame::DIR_RIGHT); break;

                // ----- game control -----
            case Keys::Space:
                if (st == SnakeGame::STATE_RUNNING || st == SnakeGame::STATE_PAUSED)
                    game->togglePause();
                else
                    game->start();
                break;
            case Keys::Enter: game->start(); break;
            case Keys::P:     game->togglePause(); break;
            case Keys::R:     if (st != SnakeGame::STATE_MENU && st != SnakeGame::STATE_LEADERBOARD) game->newGame(); break;
            case Keys::H:
                if (st == SnakeGame::STATE_MENU) game->showLeaderboards();
                else if (st == SnakeGame::STATE_LEADERBOARD) game->backToMenu();
                break;
            case Keys::M:
            case Keys::Escape: game->backToMenu(); break;

                // ----- backdoor keys (for the demo) -----
            case Keys::G:     game->cheatGrow(5); break;
            case Keys::I:     game->cheatToggleInvincible(); break;
            case Keys::L:     game->cheatSkip(); break;
            case Keys::B:     game->cheatSpawnItem(); break;
            case Keys::T:     game->cheatTimeAlmostUp(); break;
            case Keys::K:     game->cheatStunBoss(); break;

            default:
                handled = false;
                break;
            }

            if (handled)
            {
                timer1->Interval = game->getTimerInterval();
                redraw();
                return true;
            }
            return Form::ProcessCmdKey(msg, keyData);
        }

        /// Typed characters (only used while entering a name)
        virtual void OnKeyPress(KeyPressEventArgs^ e) override
        {
            if (game->getState() == SnakeGame::STATE_NAMEENTRY)
            {
                wchar_t c = e->KeyChar;
                if (c >= 32 && c < 127)
                {
                    game->nameAddChar((char)c);   // wchar_t -> char (ASCII only)
                }
                e->Handled = true;
                redraw();
            }
            Form::OnKeyPress(e);
        }

    private:
        // =================================================================
        // Drawing
        // =================================================================
        /// Convert a grid cell to a pixel rectangle (inset = shrink by this many pixels)
        System::Drawing::Rectangle cellRect(SnakeGame::position p, int inset)
        {
            int cs = SnakeGame::CELL_SIZE;
            return System::Drawing::Rectangle(SnakeGame::BOARD_X + p.X * cs + inset, SnakeGame::BOARD_Y + p.Y * cs + inset,
                cs - 2 * inset, cs - 2 * inset);
        }

        void plot_HMI(Graphics^ target)
        {
            Graphics^ e1 = Graphics::FromImage(canvas);
            e1->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
            e1->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
            e1->Clear(Color::FromArgb(13, 17, 23));

            int cs = SnakeGame::CELL_SIZE;
            int boardW = SnakeGame::GRID_W * cs;
            int boardH = SnakeGame::GRID_H * cs;

            // ---- board and grid lines ----
            e1->FillRectangle(brushBoard, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);
            for (int x = 1; x < SnakeGame::GRID_W; x++)
                e1->DrawLine(penGrid, SnakeGame::BOARD_X + x * cs, SnakeGame::BOARD_Y, SnakeGame::BOARD_X + x * cs, SnakeGame::BOARD_Y + boardH);
            for (int y = 1; y < SnakeGame::GRID_H; y++)
                e1->DrawLine(penGrid, SnakeGame::BOARD_X, SnakeGame::BOARD_Y + y * cs, SnakeGame::BOARD_X + boardW, SnakeGame::BOARD_Y + y * cs);
            e1->DrawRectangle(penBorder, SnakeGame::BOARD_X - 1, SnakeGame::BOARD_Y - 1, boardW + 1, boardH + 1);

            // ---- obstacles ----
            for (int i = 0; i < game->getObstacleCount(); i++)
            {
                const SnakeGame::Obstacle& obs = game->getObstacle(i);
                if (obs.IsEnable())
                    e1->FillRectangle(brushObstacle, cellRect(obs.getPosition(), 1));
            }

            // ---- food ----
            if (game->getFood().IsEnable())
                e1->FillEllipse(brushFood, cellRect(game->getFood().getPosition(), 3));

            // ---- special item: colored circle + letter, life bar below ----
            const SnakeGame::Item* item = game->getActiveItem();
            if (item != nullptr)
            {
                int t = (int)item->getType();
                System::Drawing::Rectangle r = cellRect(item->getPosition(), 1);
                e1->FillEllipse(brushItem[t], r);
                StringFormat^ mid = gcnew StringFormat();
                mid->Alignment = StringAlignment::Center;
                mid->LineAlignment = StringAlignment::Center;
                e1->DrawString(itemLetter[t], fontItem, brushEye, RectangleF((float)r.X, (float)r.Y + 1.0f, (float)r.Width, (float)r.Height), mid);
                int barW = (cs - 2) * item->getLifeMs() / item->getMaxLifeMs();
                e1->FillRectangle(brushItem[t], r.X, r.Bottom + 1, barW, 2);
            }

            // ---- snake (draw tail to head so the head is on top) ----
            const SnakeGame::Snake& snake = game->getSnake();
            for (int i = snake.getLength() - 1; i >= 0; i--)
            {
                System::Drawing::Rectangle r = cellRect(snake.getBody(i), 1);
                if (i == 0)
                    e1->FillRectangle(brushSnakeHead, r);
                else
                    e1->FillRectangle(brushSnakeBody, r);
            }
            drawEyes(e1, snake);

            // ---- boss (AI snake), only while it is awake ----
            if (game->HasBoss() && game->getBoss().IsEnable())
            {
                const SnakeGame::AISnake& boss = game->getBoss();
                for (int i = boss.getLength() - 1; i >= 0; i--)
                {
                    System::Drawing::Rectangle r = cellRect(boss.getBody(i), 1);
                    if (i == 0)
                        e1->FillRectangle(brushBossHead, r);
                    else
                        e1->FillRectangle(brushBossBody, r);
                }
                drawEyes(e1, boss);   // an AISnake is a Snake, so the same function works
            }

            // ---- right-side info panel ----
            plot_HUD(e1);

            // ---- start menu or state message ----
            if (game->getState() == SnakeGame::STATE_MENU)
                plot_menu(e1, boardW, boardH);
            else if (game->getState() == SnakeGame::STATE_LEADERBOARD)
                plot_rank_screen(e1, boardW, boardH);
            else
                plot_overlay(e1, boardW, boardH);

            target->DrawImage(canvas, 0, 0);
            delete e1;
        }

        /// Draw two eyes on the head, facing the moving direction
        void drawEyes(Graphics^ e1, const SnakeGame::Snake& snake)
        {
            System::Drawing::Rectangle h = cellRect(snake.getBody(0), 1);
            int s = 4;
            int cx = h.X + h.Width / 2, cy = h.Y + h.Height / 2;
            int ax, ay, bx, by;
            switch (snake.getDirection())
            {
            case SnakeGame::DIR_UP:    ax = cx - 5; ay = cy - 5; bx = cx + 1; by = cy - 5; break;
            case SnakeGame::DIR_DOWN:  ax = cx - 5; ay = cy + 1; bx = cx + 1; by = cy + 1; break;
            case SnakeGame::DIR_LEFT:  ax = cx - 5; ay = cy - 5; bx = cx - 5; by = cy + 1; break;
            default:                   ax = cx + 1; ay = cy - 5; bx = cx + 1; by = cy + 1; break;
            }
            e1->FillEllipse(brushEye, ax, ay, s, s);
            e1->FillEllipse(brushEye, bx, by, s, s);
        }

        /// Mode name + difficulty, e.g. "Classic - Normal"
        String^ modeText(void)
        {
            return String::Format(L"{0} - {1}",
                gcnew String(SnakeGame::GameManager::getModeName(game->getMode())),
                gcnew String(SnakeGame::GameManager::getDifficultyName(game->getDifficulty())));
        }

        void plot_HUD(Graphics^ e1)
        {
            float x = (float)SnakeGame::HUD_X;
            float y = (float)SnakeGame::BOARD_Y;
            float line = 30.0f;    // line height for fontHud
            float smallLine = 21.0f;   // line height for fontSmall

            e1->DrawString(L"SNAKE", fontTitle, brushSnakeBody, x, y);
            y += 48;

            if (game->getState() != SnakeGame::STATE_MENU && game->getState() != SnakeGame::STATE_LEADERBOARD)
            {
                e1->DrawString(modeText(), fontSmall, brushDim, x + 2, y); y += smallLine + 8;
                e1->DrawString(String::Format(L"Score  {0}", game->getScore()), fontHud, brushText, x, y);     y += line;
                e1->DrawString(String::Format(L"Best   {0}", game->getHighScore()), fontHud, brushText, x, y); y += line;

                if (game->getMode() == SnakeGame::MODE_LEVEL)
                {
                    e1->DrawString(String::Format(L"Stage  {0}/{1}", game->getStageNumber(), SnakeGame::StageLibrary::getStageCount()),
                        fontHud, brushText, x, y); y += line - 4;
                    e1->DrawString(gcnew String(game->getStageName()), fontSmall, brushDim, x + 2, y); y += smallLine + 4;
                    e1->DrawString(String::Format(L"Food   {0}/{1}", game->getFoodEaten(), game->getFoodTarget()), fontHud, brushText, x, y); y += line;
                    if (game->HasBoss())
                    {
                        if (game->getBoss().IsEnable())
                            e1->DrawString(String::Format(L"Boss   {0}/{1}", game->getBossFood(), game->getFoodTarget()), fontHud, brushBossBody, x, y);
                        else
                            e1->DrawString(String::Format(L"Boss   KO {0:F1} s", game->getBossStunMs() / 1000.0), fontHud, brushBossBody, x, y);
                        y += line;
                    }

                    // lives: one red dot per life
                    e1->DrawString(L"Lives", fontHud, brushText, x, y);
                    for (int i = 0; i < game->getLives(); i++)
                        e1->FillEllipse(brushFood, x + 90.0f + i * 24.0f, y + 5.0f, 18.0f, 18.0f);
                    y += line;
                }
                else
                {
                    if (game->getMode() == SnakeGame::MODE_TIMEATTACK)
                    {
                        double sec = game->getTimeLeftMs() / 1000.0;
                        SolidBrush^ b = brushText;
                        if (sec < 10.0) b = brushFood;   // last 10 seconds in red
                        e1->DrawString(String::Format(L"Time   {0:F1}", sec), fontHud, b, x, y); y += line;
                    }
                    e1->DrawString(String::Format(L"Level  {0}/{1}", game->getSpeedLevel(), (int)SnakeGame::GameManager::MAX_LEVEL),
                        fontHud, brushText, x, y); y += line;
                    e1->DrawString(String::Format(L"Length {0}", game->getSnake().getLength()), fontHud, brushText, x, y); y += line;
                }

                // speed effect from Speed Down / Poison
                const SnakeGame::SpeedEffect& fx = game->getSpeedEffect();
                if (fx.timeLeftMs > 0)
                {
                    if (fx.deltaMs > 0)
                        e1->DrawString(String::Format(L"Slow   {0:F1} s", fx.timeLeftMs / 1000.0), fontHud, brushItem[SnakeGame::ITEM_SLOW], x, y);
                    else
                        e1->DrawString(String::Format(L"Fast   {0:F1} s", fx.timeLeftMs / 1000.0), fontHud, brushItem[SnakeGame::ITEM_POISON], x, y);
                }
                y += line;

                // "Got: ..." for 2 seconds after eating an item
                const SnakeGame::Item* got = game->getLastItem();
                if (got != nullptr && game->getLastItemMsgMs() > 0)
                {
                    e1->DrawString(String::Format(L"Got: {0} ({1:+0;-0})", gcnew String(got->getName()), got->getScore()),
                        fontSmall, brushItem[(int)got->getType()], x, y);
                }
                y += smallLine + 6;
            }
            else
            {
                // menu: item legend + key help
                e1->DrawString(L"Items", fontHud, brushText, x, y); y += line;
                array<String^>^ legend = gcnew array<String^>(SnakeGame::ITEM_TYPE_COUNT);
                legend[SnakeGame::ITEM_GOLDEN] = L"Golden  +1 len  +30";
                legend[SnakeGame::ITEM_SLOW] = L"Slow    5 s     +5";
                legend[SnakeGame::ITEM_SHRINK] = L"Shrink  -3 len  +5";
                legend[SnakeGame::ITEM_POISON] = L"Poison  +3 fast -10";
                e1->FillEllipse(brushFood, x, y + 3.0f, 14.0f, 14.0f);
                e1->DrawString(L"Food    +1 len  +10", fontSmall, brushDim, x + 22.0f, y); y += smallLine;
                for (int t = 0; t < SnakeGame::ITEM_TYPE_COUNT; t++)
                {
                    e1->FillEllipse(brushItem[t], x, y + 3.0f, 14.0f, 14.0f);
                    e1->DrawString(legend[t], fontSmall, brushDim, x + 22.0f, y);
                    y += smallLine;
                }
                y += 20.0f;
            }

            e1->DrawString(L"Arrows/WASD  move", fontSmall, brushDim, x, y);   y += smallLine;
            e1->DrawString(L"Space  start/pause", fontSmall, brushDim, x, y);  y += smallLine;
            e1->DrawString(L"R restart   M/Esc menu", fontSmall, brushDim, x, y); y += smallLine;
            e1->DrawString(L"H leaderboard (in menu)", fontSmall, brushDim, x, y); y += smallLine + 10;

            e1->DrawString(L"Backdoor keys", fontSmall, brushBonus, x, y);     y += smallLine;
            e1->DrawString(L"G grow+5    B next item", fontSmall, brushDim, x, y); y += smallLine;
            e1->DrawString(L"L skip      K stun boss", fontSmall, brushDim, x, y); y += smallLine;
            e1->DrawString(L"T time->5s", fontSmall, brushDim, x, y);         y += smallLine;
            if (game->IsInvincible())
                e1->DrawString(L"I invincible [ON]", fontSmall, brushBonus, x, y);
            else
                e1->DrawString(L"I invincible [off]", fontSmall, brushDim, x, y);
            y += smallLine + 10;

            e1->DrawString(String::Format(L"objects {0}  tick {1}",
                SnakeGame::GameObject::getObjectCount(), system_counter),
                fontSmall, brushDim, x, y);
        }

        /// Start menu: choose mode (Up/Down) and difficulty (Left/Right)
        void plot_menu(Graphics^ e1, int boardW, int boardH)
        {
            float bx = (float)SnakeGame::BOARD_X;
            float by = (float)SnakeGame::BOARD_Y;
            e1->FillRectangle(brushMenuBack, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);

            StringFormat^ center = gcnew StringFormat();
            center->Alignment = StringAlignment::Center;
            center->LineAlignment = StringAlignment::Center;

            e1->DrawString(L"SNAKE", fontBig, brushSnakeBody, RectangleF(bx, by + 40.0f, (float)boardW, 70.0f), center);

            array<String^>^ notes = gcnew array<String^>(SnakeGame::MODE_COUNT);
            notes[SnakeGame::MODE_CLASSIC] = L"No time limit, the border wraps around";
            notes[SnakeGame::MODE_TIMEATTACK] = L"Score as much as you can in 90 seconds";
            notes[SnakeGame::MODE_LEVEL] = L"3 stages + a BOSS stage, 3 lives";

            float y = by + 140.0f;
            for (int m = 0; m < SnakeGame::MODE_COUNT; m++)
            {
                SnakeGame::GameMode gm = (SnakeGame::GameMode)m;
                String^ name = gcnew String(SnakeGame::GameManager::getModeName(gm));
                bool selected = (m == game->getMenuIndex());
                if (selected)
                    e1->DrawString(String::Format(L"> {0} <", name), fontMenu, brushSnakeBody,
                        RectangleF(bx, y, (float)boardW, 40.0f), center);
                else
                    e1->DrawString(name, fontMenu, brushDim, RectangleF(bx, y, (float)boardW, 40.0f), center);
                e1->DrawString(String::Format(L"{0}   (best {1})", notes[m], game->getHighScore(gm)), fontSmall,
                    selected ? brushText : brushDim, RectangleF(bx, y + 38.0f, (float)boardW, 24.0f), center);
                y += 85.0f;
            }

            String^ diff = gcnew String(SnakeGame::GameManager::getDifficultyName(game->getDifficulty()));
            e1->DrawString(String::Format(L"Difficulty   < {0} >", diff), fontSub, brushBonus,
                RectangleF(bx, y + 10.0f, (float)boardW, 34.0f), center);
            e1->DrawString(L"Up/Down: mode   Left/Right: difficulty   Space: start   H: leaderboard", fontSmall, brushDim,
                RectangleF(bx, y + 60.0f, (float)boardW, 24.0f), center);
        }

        /// Why the last life was lost, as a short sentence
        String^ deathText(void)
        {
            switch (game->getDeathReason())
            {
            case SnakeGame::DEATH_HIT_BOSS: return L"You hit the boss!";
            case SnakeGame::DEATH_BOSS_WON: return String::Format(L"The boss ate {0} food first!", game->getFoodTarget());
            default:                        return L"You crashed!";
            }
        }

        /// Big message in the middle of the board (nothing while running)
        void plot_overlay(Graphics^ e1, int boardW, int boardH)
        {
            String^ title = nullptr;
            String^ sub = nullptr;
            String^ record = L"Score ";
            if (game->IsNewRecord())
                record = L"New record! ";
            switch (game->getState())
            {
            case SnakeGame::STATE_READY:
                if (game->getMode() == SnakeGame::MODE_LEVEL && game->HasBoss())
                {
                    title = L"BOSS STAGE";
                    sub = String::Format(L"Eat {0} food before the orange boss does!\nPress Space or an arrow key",
                        game->getFoodTarget());
                }
                else if (game->getMode() == SnakeGame::MODE_LEVEL)
                {
                    title = String::Format(L"STAGE {0}", game->getStageNumber());
                    sub = String::Format(L"{0}  -  eat {1} food\nPress Space or an arrow key",
                        gcnew String(game->getStageName()), game->getFoodTarget());
                }
                else if (game->getMode() == SnakeGame::MODE_TIMEATTACK)
                {
                    title = L"TIME ATTACK";
                    sub = String::Format(L"{0} seconds  -  {1}\nPress Space or an arrow key",
                        (int)SnakeGame::GameManager::TIME_LIMIT_MS / 1000,
                        gcnew String(SnakeGame::GameManager::getDifficultyName(game->getDifficulty())));
                }
                else
                {
                    title = L"CLASSIC";
                    sub = String::Format(L"{0}  -  the border wraps around\nPress Space or an arrow key",
                        gcnew String(SnakeGame::GameManager::getDifficultyName(game->getDifficulty())));
                }
                break;
            case SnakeGame::STATE_PAUSED:
                title = L"PAUSED";
                sub = L"Press Space to continue\nM = menu";
                break;
            case SnakeGame::STATE_LIFELOST:
                title = L"OUCH!";
                sub = String::Format(L"{0}   Lives left: {1}\nPress Space to try again", deathText(), game->getLives());
                break;
            case SnakeGame::STATE_STAGECLEAR:
                title = String::Format(L"STAGE {0} CLEAR!", game->getStageNumber());
                if (SnakeGame::StageLibrary::HasBoss(game->getStageNumber()))   // next stage index = current number
                    sub = String::Format(L"Clear bonus +{0}\nPress Space to face the BOSS", game->getLastClearBonus());
                else
                    sub = String::Format(L"Clear bonus +{0}\nPress Space for the next stage", game->getLastClearBonus());
                break;
            case SnakeGame::STATE_WIN:
                plot_result(e1, boardW, boardH, L"YOU WIN!", String::Format(L"{0}{1}", record, game->getScore()));
                return;
            case SnakeGame::STATE_TIMEUP:
                plot_result(e1, boardW, boardH, L"TIME UP!", String::Format(L"{0}{1}", record, game->getScore()));
                return;
            case SnakeGame::STATE_GAMEOVER:
                if (game->getMode() == SnakeGame::MODE_LEVEL)
                    sub = String::Format(L"{0}   {1}{2}", deathText(), record, game->getScore());
                else
                    sub = String::Format(L"{0}{1}", record, game->getScore());
                plot_result(e1, boardW, boardH, L"GAME OVER", sub);
                return;
            case SnakeGame::STATE_NAMEENTRY:
                plot_name_entry(e1, boardW, boardH);
                return;
            default:
                return;   // nothing to show while running
            }

            e1->FillRectangle(brushOverlay, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);
            StringFormat^ center = gcnew StringFormat();
            center->Alignment = StringAlignment::Center;
            center->LineAlignment = StringAlignment::Center;
            RectangleF top = RectangleF((float)SnakeGame::BOARD_X, (float)SnakeGame::BOARD_Y, (float)boardW, boardH / 2.0f);
            RectangleF bottom = RectangleF((float)SnakeGame::BOARD_X, SnakeGame::BOARD_Y + boardH / 2.0f + 10, (float)boardW, 70.0f);
            e1->DrawString(title, fontBig, brushText, top, center);
            e1->DrawString(sub, fontSub, brushDim, bottom, center);
        }

        // =================================================================
        // Leaderboard drawing
        // =================================================================
        /// Top-10 table of one mode; row "highlight" (0 = first) is colored, -1 = none
        void drawRankTable(Graphics^ e1, const SnakeGame::Leaderboard& lb, float top, int highlight)
        {
            float boardW = (float)(SnakeGame::GRID_W * SnakeGame::CELL_SIZE);
            float tableW = 320.0f;
            float left = SnakeGame::BOARD_X + (boardW - tableW) / 2.0f;
            float rowH = 27.0f;
            String^ hash = L"#";
            String^ nameHead = L"Name";
            String^ scoreHead = L"Score";
            String^ dash = L"---";
            String^ empty = L"";

            e1->DrawString(String::Format(L"{0,2}  {1,-12}  {2,7}", hash, nameHead, scoreHead), fontHud, brushDim, left, top);
            for (int i = 0; i < SnakeGame::Leaderboard::MAX_ENTRIES; i++)
            {
                float y = top + rowH * (i + 1) + 4.0f;
                String^ row;
                if (i < lb.getCount())
                {
                    const SnakeGame::ScoreEntry& entry = lb.getEntry(i);
                    row = String::Format(L"{0,2}  {1,-12}  {2,7}", i + 1, gcnew String(entry.name), entry.score);
                }
                else
                {
                    row = String::Format(L"{0,2}  {1,-12}  {2,7}", i + 1, dash, empty);
                }

                if (i == highlight)
                {
                    e1->FillRectangle(brushOverlay, left - 8.0f, y - 2.0f, tableW + 16.0f, rowH);
                    e1->DrawString(row, fontHud, brushBonus, left, y);
                }
                else if (i < lb.getCount())
                    e1->DrawString(row, fontHud, brushText, left, y);
                else
                    e1->DrawString(row, fontHud, brushDim, left, y);
            }
        }

        /// GAME OVER / TIME UP / YOU WIN: result line + this mode's top 10
        void plot_result(Graphics^ e1, int boardW, int boardH, String^ title, String^ result)
        {
            float bx = (float)SnakeGame::BOARD_X;
            float by = (float)SnakeGame::BOARD_Y;
            e1->FillRectangle(brushMenuBack, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);
            StringFormat^ center = gcnew StringFormat();
            center->Alignment = StringAlignment::Center;
            center->LineAlignment = StringAlignment::Center;

            e1->DrawString(title, fontBig, brushText, RectangleF(bx, by + 15.0f, (float)boardW, 70.0f), center);
            e1->DrawString(result, fontSub, brushBonus, RectangleF(bx, by + 88.0f, (float)boardW, 30.0f), center);
            e1->DrawString(String::Format(L"{0} - Top 10", gcnew String(SnakeGame::GameManager::getModeName(game->getMode()))),
                fontSmall, brushDim, RectangleF(bx, by + 125.0f, (float)boardW, 24.0f), center);
            drawRankTable(e1, game->getLeaderboard(game->getMode()), by + 152.0f, game->getLastRank());
            e1->DrawString(L"Space = play again    M = menu", fontSub, brushDim,
                RectangleF(bx, by + boardH - 55.0f, (float)boardW, 30.0f), center);
        }

        /// Score made the top 10: type a name
        void plot_name_entry(Graphics^ e1, int boardW, int boardH)
        {
            float bx = (float)SnakeGame::BOARD_X;
            float by = (float)SnakeGame::BOARD_Y;
            e1->FillRectangle(brushMenuBack, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);
            StringFormat^ center = gcnew StringFormat();
            center->Alignment = StringAlignment::Center;
            center->LineAlignment = StringAlignment::Center;

            String^ why = L"GAME OVER";
            if (game->getFinalState() == SnakeGame::STATE_WIN) why = L"YOU WIN!";
            if (game->getFinalState() == SnakeGame::STATE_TIMEUP) why = L"TIME UP!";
            String^ title = L"TOP 10!";
            if (game->IsNewRecord()) title = L"NEW RECORD!";

            e1->DrawString(why, fontSub, brushDim, RectangleF(bx, by + 70.0f, (float)boardW, 30.0f), center);
            e1->DrawString(title, fontBig, brushBonus, RectangleF(bx, by + 105.0f, (float)boardW, 70.0f), center);
            e1->DrawString(String::Format(L"{0}   Score {1}   Rank #{2}",
                gcnew String(SnakeGame::GameManager::getModeName(game->getMode())),
                game->getScore(), game->getPendingRank() + 1),
                fontSub, brushText, RectangleF(bx, by + 185.0f, (float)boardW, 30.0f), center);

            // name box with a blinking cursor
            String^ cursor = L" ";
            if ((system_counter / 3) % 2 == 0) cursor = L"_";
            float boxW = 420.0f;
            float boxX = bx + (boardW - boxW) / 2.0f;
            e1->DrawRectangle(penBorder, boxX, by + 250.0f, boxW, 56.0f);
            e1->DrawString(String::Format(L"{0}{1}", gcnew String(game->getTypedName()), cursor), fontMenu, brushSnakeBody,
                RectangleF(boxX, by + 250.0f, boxW, 56.0f), center);

            e1->DrawString(L"Type your name (A-Z, 0-9, max 12)", fontSmall, brushDim,
                RectangleF(bx, by + 325.0f, (float)boardW, 24.0f), center);
            e1->DrawString(L"Enter = save    Backspace = delete    Esc = skip", fontSmall, brushDim,
                RectangleF(bx, by + 350.0f, (float)boardW, 24.0f), center);
        }

        /// Leaderboard screen from the menu (Left/Right change the mode)
        void plot_rank_screen(Graphics^ e1, int boardW, int boardH)
        {
            float bx = (float)SnakeGame::BOARD_X;
            float by = (float)SnakeGame::BOARD_Y;
            e1->FillRectangle(brushMenuBack, SnakeGame::BOARD_X, SnakeGame::BOARD_Y, boardW, boardH);
            StringFormat^ center = gcnew StringFormat();
            center->Alignment = StringAlignment::Center;
            center->LineAlignment = StringAlignment::Center;

            e1->DrawString(L"LEADERBOARD", fontBig, brushSnakeBody, RectangleF(bx, by + 15.0f, (float)boardW, 70.0f), center);

            // mode tabs: the selected one is highlighted
            float tabW = (float)boardW / SnakeGame::MODE_COUNT;
            for (int m = 0; m < SnakeGame::MODE_COUNT; m++)
            {
                String^ name = gcnew String(SnakeGame::GameManager::getModeName((SnakeGame::GameMode)m));
                RectangleF r = RectangleF(bx + tabW * m, by + 95.0f, tabW, 36.0f);
                if (m == (int)game->getViewMode())
                    e1->DrawString(String::Format(L"< {0} >", name), fontSub, brushBonus, r, center);
                else
                    e1->DrawString(name, fontSub, brushDim, r, center);
            }

            drawRankTable(e1, game->getLeaderboard(game->getViewMode()), by + 152.0f, -1);
            e1->DrawString(L"Left/Right: mode    H / Esc / Space: back", fontSmall, brushDim,
                RectangleF(bx, by + boardH - 50.0f, (float)boardW, 24.0f), center);
        }
    };
}
