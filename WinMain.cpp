#define UNICODE
#define _UNICODE
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <algorithm>
namespace Gdiplus { using std::min; using std::max; }
#include <gdiplus.h>
#include <functional>
#include "../src/Games/SUS_Tic_Tac_Toe/SUS_Tic_Tac_Toe.h"
#include "../src/Games/Four_in_a_row/Four_in_a_row.h"
#include "../src/Games/Five_by_Five_Tic_Tac_Toe/Five_by_Five_Tic_Tac_Toe.h"
#include "../src/Games/word_Tic_Tac_Toe/word_Tic_Tac_Toe.h"
#include "../src/Games/Misere_Tic_Tac_Toe/Misere_Tic_Tac_Toe.h"
#include "../src/Games/Diamond_Tic_Tac_Toe/Diamond_Tic_Tac_Toe.h"
#include "../src/Games/Four_by_Four_Tic_Tac_Toe/Four_by_Four_Tic_Tac_Toe.h"
#include "../src/Games/Pyramid_Tic_Tac_Toe/Pyramid_Tic_Tac_Toe.h"
#include "../src/Games/Numerical_tic_tac_toe/Numerical_tic_tac_toe.h"
#include "../src/Games/Obstacles_Tic_Tac_Toe/Obstacles_Tic_Tac_Toe.h"
#include "../src/Games/Infinity_Tic_Tac_Toe/Infinity_Tic_Tac_Toe.h"

using Gdiplus::RectF;
using Gdiplus::Color;

enum Id { SUS, FOUR, FIVE, WORDGAME, MISERE, DIAMOND, MOVE4, PYRAMID, NUMERIC, OBSTACLE, INFINITYGAME };
struct Info { const wchar_t *name, *tag, *rules; };
static const Info G[11] = {
 {L"SUS", L"Spell S-U-S to score", L"Player 1 places S, Player 2 places U.\nYou score a point when your move completes an S-U-S line.\nMost points when the 3×3 board is full wins."},
 {L"Four in a Row", L"Drop and connect four", L"Click a column to drop your piece.\nConnect four across, down or diagonally to win."},
 {L"5×5 Tic-Tac-Toe", L"Most threes wins", L"Take turns for 24 moves on a 5×5 board.\nEvery three in a row scores a point.\nMost points wins."},
 {L"Word Tic-Tac-Toe", L"Make a three-letter word", L"Pick a letter, then click a cell.\nComplete a real 3-letter word in any row, column or diagonal to win."},
 {L"Misère", L"Don’t make three", L"Play like Tic-Tac-Toe, but the player who makes three in a row loses."},
 {L"Diamond", L"Two lines at once", L"Make a line of 3 and a line of 4 in different directions.\nThe two lines may share only one cell."},
 {L"4×4 Moving", L"Slide your tokens", L"Click one of your tokens, then an empty cell beside it (no diagonals).\nLine up three to win."},
 {L"Pyramid", L"Three on a pyramid", L"The board has rows of 1, 3 and 5 cells.\nGet three in a line to win."},
 {L"Numerical", L"Add up to 15", L"Player 1 uses odd numbers, Player 2 even.\nEach number is used once.\nComplete a line that totals 15."},
 {L"Obstacles", L"The board fills up", L"Connect four on a 6×6 board.\nAfter each round, two random cells become blocked."},
 {L"Infinity", L"Old marks vanish", L"Only six marks stay on the board. A seventh removes the oldest.\nMake three in a row to win."}};

struct Session {
  virtual ~Session() = default;
  virtual int cell(int r, int c) = 0;
  virtual int rows() = 0; virtual int cols() = 0;
  virtual int turn() = 0;
  virtual bool human() = 0;
  virtual bgf::GameStatus status() = 0;
  virtual bool play(int r, int c, int sym, int fr, int fc) = 0;
  virtual void ai() = 0;
};
template <class T> struct Impl : Session {
  std::shared_ptr<bgf::Board<T>> b;
  std::array<std::shared_ptr<bgf::Player<T>>, 2> p;
  bgf::GameEngine<T> e; bool word;
  Impl(std::shared_ptr<bgf::Board<T>> board, std::array<std::shared_ptr<bgf::Player<T>>, 2> pl, bool w)
    : b(board), p(pl), e(board, pl), word(w) {}
  int cell(int r, int c) override { return (int)b->get_cell(r, c); }
  int rows() override { return b->get_rows(); }
  int cols() override { return b->get_columns(); }
  int turn() override { return e.get_current_player().get_symbol() == p[1]->get_symbol(); }
  bool human() override { return e.get_current_player().get_type() == bgf::PlayerType::HUMAN; }
  bgf::GameStatus status() override { return e.get_status(); }
  bool play(int r, int c, int sym, int fr, int fc) override {
    if (fr < 0) return e.submit_move(bgf::Move<T>(r, c, (T)sym));
    return e.submit_move(bgf::Move<T>(r, c, (T)sym, fr, fc));
  }
  void ai() override {
    if (word && e.get_current_player().get_type() == bgf::PlayerType::RANDOM) {
      auto m = b->get_valid_moves((T)('A' + rand() % 26));
      if (!m.empty()) e.submit_move(m[rand() % m.size()]);
    } else e.step_ai();
  }
};

enum Screen { HOME, SETUP, PLAY };
static HWND wnd;
static std::wstring names[2];
static int editing = -1;
static bool banner = true;
static void sound(const wchar_t* f) { PlaySound(f, nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT); }
static std::wstring playerName(int i) { return !names[i].empty() ? names[i] : i ? L"Player 2" : L"Player 1"; }
static Screen screen = HOME;
static int game = 0, kind[2] = {0, 0}, pick = 0, selR = -1, selC = -1, score[2], pts[2];
static bool full = false, counted = false;
static WINDOWPLACEMENT place = {sizeof(place)};
static std::unique_ptr<Session> s;
static std::vector<std::pair<RectF, std::function<void()>>> hits;
static Gdiplus::PointF mouse;
static float zoom = 1, offX = 0, offY = 0;
static Gdiplus::Image *logo, *icon;

template <class T> std::unique_ptr<Session> make(std::shared_ptr<bgf::Board<T>> b, T a, T c) {
  std::array<std::shared_ptr<bgf::Player<T>>, 2> p;
  T sym[2] = {a, c};
  for (int i = 0; i < 2; i++) {
    std::string n = i ? "Player 2" : "Player 1";
    if (kind[i] == 1) p[i] = std::make_shared<bgf::RandomPlayer<T>>(n, sym[i]);
    else p[i] = std::make_shared<bgf::Player<T>>(n, sym[i], bgf::PlayerType::HUMAN);
    if constexpr (std::is_same_v<T, char>) {
      if (kind[i] == 2 && game == MISERE) p[i] = std::make_shared<Misere_AI_Player>(n, sym[i]);
      if (kind[i] == 2 && game == WORDGAME) p[i] = std::make_shared<Word_AI_Player>(n, sym[i]);
    }
  }
  return std::make_unique<Impl<T>>(b, p, game == WORDGAME);
}
static void schedule() {
  KillTimer(wnd, 1);
  if (screen == PLAY && s->status() == bgf::GameStatus::IN_PROGRESS && !s->human()) SetTimer(wnd, 1, 600, nullptr);
}
static void start() {
  auto C = [](bgf::Board<char>* b) { return make<char>(std::shared_ptr<bgf::Board<char>>(b), 'X', 'O'); };
  switch (game) {
    case SUS: s = make<char>(std::make_shared<SUS_Board>(), 'S', 'U'); break;
    case FOUR: s = C(new Four_Board); break;
    case FIVE: s = C(new Five_Board); break;
    case WORDGAME: s = C(new Word_Board); break;
    case MISERE: s = C(new Misere_Board); break;
    case DIAMOND: s = C(new Diamond_Board); break;
    case MOVE4: s = C(new Four_by_Four_Board); break;
    case PYRAMID: s = C(new Pyramid_Board); break;
    case NUMERIC: s = make<int>(std::make_shared<Numerical_Board>(), 1, 2); break;
    case OBSTACLE: s = C(new Obstacles_Board); break;
    default: s = C(new Infinity_Board);
  }
  screen = PLAY; pick = 0; selR = selC = -1; score[0] = score[1] = 0; counted = false; banner = true;
  schedule();
}
// Lines of three completed, used for the SUS and 5x5 live score
static int lines(int who) {
  int n = 0, d[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
  for (int r = 0; r < s->rows(); r++) for (int c = 0; c < s->cols(); c++) for (auto& v : d) {
    int er = r + 2 * v[0], ec = c + 2 * v[1];
    if (er >= s->rows() || ec < 0 || ec >= s->cols()) continue;
    int a = s->cell(r, c), m = s->cell(r + v[0], c + v[1]), z = s->cell(er, ec);
    int mark = who ? 'O' : 'X';
    n += game == SUS ? (a == 'S' && m == 'U' && z == 'S') : (a == mark && m == mark && z == mark);
  }
  return n;
}
template <class F> static void apply(F move) {
  int who = s->turn(), before = lines(who);
  move();
  if (game == SUS || game == FIVE) score[who] += lines(who) - before;
  auto st = s->status();
  if (st != bgf::GameStatus::IN_PROGRESS && !counted) {
    counted = true;
    if (st == bgf::GameStatus::DRAW) { pts[0]++; pts[1]++; }
    else pts[st == bgf::GameStatus::WIN ? s->turn() : 1 - s->turn()] += 3;
    int w = st == bgf::GameStatus::WIN ? s->turn() : 1 - s->turn();
    bool lost = kind[w] != 0 && kind[1 - w] == 0;  // a computer beat a human
    sound(st == bgf::GameStatus::DRAW ? L"assets\\draw.wav" : lost ? L"assets\\lose.wav" : L"assets\\win.wav");
  }
  schedule();
}
static void click(int r, int c) {
  if (!s->human() || s->status() != bgf::GameStatus::IN_PROGRESS) return;
  int t = s->turn(), sym = t ? 'O' : 'X';
  if (game == SUS) sym = t ? 'U' : 'S';
  if (game == WORDGAME || game == NUMERIC) { if (!pick) return; sym = pick; }
  if (game == FOUR) for (r = 5; r > 0 && s->cell(r, c) != ' '; r--) {}
  if (game == MOVE4 && s->cell(r, c) == sym) { selR = r; selC = c; return; }
  if (game == MOVE4 && selR < 0) return;
  apply([&] { if (s->play(r, c, sym, selR, selC)) { pick = 0; selR = selC = -1; } });
}
static void fullscreen() {
  full = !full;
  DWORD st = GetWindowLong(wnd, GWL_STYLE);
  if (full) {
    MONITORINFO mi = {sizeof(mi)};
    GetWindowPlacement(wnd, &place);
    GetMonitorInfo(MonitorFromWindow(wnd, MONITOR_DEFAULTTONEAREST), &mi);
    SetWindowLong(wnd, GWL_STYLE, st & ~WS_OVERLAPPEDWINDOW);
    RECT r = mi.rcMonitor;
    SetWindowPos(wnd, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED);
  } else {
    SetWindowLong(wnd, GWL_STYLE, st | WS_OVERLAPPEDWINDOW);
    SetWindowPlacement(wnd, &place);
    SetWindowPos(wnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
  }
}

static const Color PINK(255,255,61,154), BLUSH(255,255,199,226), PLUM(255,66,10,62), DEEP(255,28,4,32), WHITE(255,255,241,248);
static void box(Gdiplus::Graphics& g, RectF r, Color a, Color b, Color edge, float rad = 18) {
  Gdiplus::GraphicsPath p; float d = rad * 2;
  p.AddArc(r.X, r.Y, d, d, 180, 90); p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
  p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90); p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
  p.CloseFigure();
  Gdiplus::LinearGradientBrush br(Gdiplus::PointF(r.X, r.Y - 1), Gdiplus::PointF(r.X, r.Y + r.Height + 1), a, b);
  g.FillPath(&br, &p);
  Gdiplus::Pen pen(edge, 2); g.DrawPath(&pen, &p);
}
static void text(Gdiplus::Graphics& g, const std::wstring& t, RectF r, float size, Color c, bool bold = false, bool center = true) {
  Gdiplus::Font f(L"Segoe UI", size, bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
  Gdiplus::StringFormat sf;
  if (center) { sf.SetAlignment(Gdiplus::StringAlignmentCenter); sf.SetLineAlignment(Gdiplus::StringAlignmentCenter); }
  Gdiplus::SolidBrush br(c);
  g.DrawString(t.c_str(), -1, &f, r, &sf, &br);
}
static void button(Gdiplus::Graphics& g, RectF r, const std::wstring& t, bool on, std::function<void()> fn) {
  bool hot = r.Contains(mouse);
  box(g, r, on ? Color(255,255,110,180) : PLUM, on ? Color(255,224,30,125) : DEEP, hot ? BLUSH : PINK, 12);
  text(g, t, r, 18, WHITE, true);
  hits.push_back({r, fn});
}
static void draw(Gdiplus::Graphics& g) {
  hits.clear();
  text(g, L"Made with \u2665 by Malak Khairy", RectF(0, 774, 1280, 24), 17, BLUSH, true);
  button(g, RectF(1130, 24, 120, 44), L"Quit", false, [] { PostMessage(wnd, WM_CLOSE, 0, 0); });
  if (screen == PLAY) button(g, RectF(650, 24, 150, 44), L"Restart", true, start);
  button(g, RectF(970, 24, 150, 44), full ? L"Exit fullscreen" : L"Fullscreen", false, fullscreen);
  if (screen == HOME) {
    float h = 150, w = h * logo->GetWidth() / logo->GetHeight();
    g.DrawImage(logo, RectF(640 - w / 2, 70, w, h));
    text(g, L"Choose a game", RectF(0, 235, 1280, 40), 24, BLUSH);
    for (int i = 0; i < 11; i++) {
      int row = i / 4, n = row == 2 ? 3 : 4;
      RectF r(640 - (n * 300 - 20) / 2.f + (i % 4) * 300.f, 295 + row * 155.f, 280, 135);
      bool hot = r.Contains(mouse);
      box(g, r, hot ? Color(255,128,20,104) : PLUM, DEEP, hot ? BLUSH : Color(255,180,35,125));
      text(g, G[i].name, RectF(r.X, r.Y + 22, r.Width, 45), 26, WHITE, true);
      text(g, G[i].tag, RectF(r.X, r.Y + 75, r.Width, 35), 17, BLUSH);
      hits.push_back({r, [i] { game = i; kind[0] = kind[1] = pts[0] = pts[1] = 0; screen = SETUP; }});
    }
    return;
  }
  g.DrawImage(icon, RectF(30, 20, 70, 70));
  text(g, G[game].name, RectF(115, 20, 700, 70), 36, WHITE, true, false);
  button(g, RectF(810, 24, 150, 44), screen == PLAY ? L"Exit game" : L"Main menu", false, [] { screen = HOME; schedule(); });
  if (screen == SETUP) {
    box(g, RectF(90, 140, 520, 560), PLUM, DEEP, PINK);
    text(g, L"How to play", RectF(125, 170, 450, 40), 28, PINK, true, false);
    text(g, G[game].rules, RectF(125, 230, 450, 440), 22, WHITE, false, false);
    bool smart = game == MISERE || game == WORDGAME;
    const wchar_t* types[3] = {L"Human", L"Random", L"Smart AI"};
    for (int p = 0; p < 2; p++) {
      float y = 200 + p * 170.f;
      text(g, p ? L"Player 2 name" : L"Player 1 name", RectF(680, y, 400, 35), 22, BLUSH, true, false);
      RectF field(680, y + 40, 495, 48);
      box(g, field, DEEP, DEEP, editing == p ? WHITE : PINK, 12);
      std::wstring shown = editing == p ? names[p] + L"|" : names[p].empty() ? L"Click to type a name" : names[p];
      text(g, shown, RectF(696, y + 50, 470, 34), 22, WHITE, false, false);
      hits.push_back({field, [p] { editing = p; }});
      for (int k = 0; k < (smart ? 3 : 2); k++)
        button(g, RectF(680 + k * 170.f, y + 100, 155, 52), types[k], kind[p] == k, [p, k] { kind[p] = k; });
    }
    button(g, RectF(680, 560, 495, 80), L"Play", true, start);
    return;
  }
  // board
  int R = s->rows(), C = s->cols();
  float cs = 600.f / std::max(R, C), x0 = 420 - cs * C / 2, y0 = 440 - cs * R / 2;
  box(g, RectF(x0 - 18, y0 - 18, cs * C + 36, cs * R + 36), PLUM, DEEP, PINK, 26);
  for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
    int v = s->cell(r, c);
    if (game == DIAMOND && abs(r - 2) + abs(c - 2) > 2) continue;
    if (game == PYRAMID && v == '#') continue;
    RectF q(x0 + c * cs + 5, y0 + r * cs + 5, cs - 10, cs - 10);
    bool sel = r == selR && c == selC, hot = q.Contains(mouse);
    box(g, q, hot ? Color(255,130,30,110) : Color(255,88,16,80), Color(255,50,6,50), sel ? WHITE : Color(255,200,40,135), 14);
    std::wstring t;
    if (game == NUMERIC) { if (v) t = std::to_wstring(v); }
    else if (v == '#') t = L"■";
    else if (v != ' ') t = std::wstring(1, (wchar_t)v);
    bool second = game == NUMERIC ? v % 2 == 0 : (v == 'O' || v == 'U');
    text(g, t, q, cs * .5f, v == '#' ? Color(255,150,90,140) : second ? BLUSH : PINK, true);
    hits.push_back({q, [r, c] { click(r, c); }});
  }
  // side panel
  auto st = s->status();
  std::wstring who = playerName(s->turn()), msg;
  if (st == bgf::GameStatus::IN_PROGRESS) msg = who + L"’s turn";
  else if (st == bgf::GameStatus::DRAW) msg = L"It’s a draw";
  else msg = playerName((st == bgf::GameStatus::WIN) == (s->turn() == 0) ? 0 : 1) + L" wins!";
  box(g, RectF(780, 110, 470, 660), PLUM, DEEP, PINK);
  text(g, msg, RectF(780, 125, 470, 60), 34, WHITE, true);
  std::wstring info = playerName(0) + L"  " + std::to_wstring(pts[0]) + L" : " + std::to_wstring(pts[1]) + L"  " + playerName(1);
  if (game == SUS || game == FIVE) info += L"   Lines " + std::to_wstring(score[0]) + L" : " + std::to_wstring(score[1]);
  text(g, info, RectF(780, 185, 470, 30), 18, BLUSH);
  text(g, G[game].rules, RectF(805, 235, 420, 180), 17, WHITE, false, false);
  if (st == bgf::GameStatus::IN_PROGRESS && s->human() && (game == WORDGAME || game == NUMERIC)) {
    int k = 0;
    for (int v = game == WORDGAME ? 'A' : (s->turn() ? 2 : 1); v <= (game == WORDGAME ? 'Z' : 9); v += game == WORDGAME ? 1 : 2) {
      bool used = false;
      if (game == NUMERIC) for (int i = 0; i < 9; i++) used |= s->cell(i / 3, i % 3) == v;
      if (used) continue;
      std::wstring t = game == WORDGAME ? std::wstring(1, (wchar_t)v) : std::to_wstring(v);
      button(g, RectF(805 + (k % 7) * 61.f, 430 + (k / 7) * 54.f, 54, 46), t, pick == v, [v] { pick = v; });
      k++;
    }
  }
  button(g, RectF(915, 690, 200, 54), L"Change players", false, [] { screen = SETUP; schedule(); });
  if (st != bgf::GameStatus::IN_PROGRESS && banner) {
    std::wstring big = L"DRAW!", small = L"Nobody wins this round";
    if (st != bgf::GameStatus::DRAW) {
      int w = st == bgf::GameStatus::WIN ? s->turn() : 1 - s->turn();
      bool solo = (kind[0] == 0) != (kind[1] == 0);
      big = !solo ? L"WIN!" : kind[w] == 0 ? L"YOU WIN!" : L"YOU LOSE";
      small = playerName(w) + L" wins, " + playerName(1 - w) + L" loses";
    }
    box(g, RectF(110, 260, 620, 340), Color(245,150,20,105), Color(245,28,4,32), BLUSH, 30);
    text(g, big, RectF(110, 285, 620, 130), 96, WHITE, true);
    text(g, small, RectF(110, 415, 620, 40), 22, BLUSH);
    button(g, RectF(135, 490, 180, 60), L"Play again", true, start);
    button(g, RectF(330, 490, 180, 60), L"See board", false, [] { banner = false; });
    button(g, RectF(525, 490, 180, 60), L"Main menu", false, [] { screen = HOME; schedule(); });
  }
}
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
  auto refresh = [h] { InvalidateRect(h, nullptr, FALSE); };
  auto at = [lp] { return Gdiplus::PointF((GET_X_LPARAM(lp) - offX) / zoom, (GET_Y_LPARAM(lp) - offY) / zoom); };
  switch (m) {
    case WM_ERASEBKGND: return 1;
    case WM_SIZE: refresh(); return 0;
    case WM_MOUSEMOVE: mouse = at(); refresh(); return 0;
    case WM_LBUTTONUP: {
      auto p = at();
      editing = -1;
      for (auto it = hits.rbegin(); it != hits.rend(); ++it) if (it->first.Contains(p)) { auto fn = it->second; fn(); break; }
      refresh(); return 0;
    }
    case WM_TIMER:
      KillTimer(h, 1);
      if (screen == PLAY) apply([] { s->ai(); });
      refresh(); return 0;
    case WM_CHAR:
      if (screen == SETUP && editing >= 0) {
        std::wstring& n = names[editing];
        if (wp == L'\b') { if (!n.empty()) n.pop_back(); }
        else if (wp == L'\t') editing = 1 - editing;
        else if (wp == L'\r') editing = -1;
        else if (wp >= 32 && n.size() < 14) n += (wchar_t)wp;
        refresh();
      }
      return 0;
    case WM_KEYDOWN:
      if (wp == VK_F11) fullscreen();
      else if (wp == VK_ESCAPE) { if (full) fullscreen(); else { screen = HOME; editing = -1; schedule(); } }
      refresh(); return 0;
    case WM_PAINT: {
      PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
      RECT rc; GetClientRect(h, &rc);
      if (rc.right > 0 && rc.bottom > 0) {
        Gdiplus::Bitmap buf(rc.right, rc.bottom);
        Gdiplus::Graphics g(&buf);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        Gdiplus::LinearGradientBrush bg(Gdiplus::Point(0, 0), Gdiplus::Point(rc.right, rc.bottom), Color(255,82,9,72), DEEP);
        g.FillRectangle(&bg, 0, 0, (int)rc.right, (int)rc.bottom);
        zoom = std::min(rc.right / 1280.f, rc.bottom / 800.f);
        offX = (rc.right - 1280 * zoom) / 2; offY = (rc.bottom - 800 * zoom) / 2;
        g.TranslateTransform(offX, offY); g.ScaleTransform(zoom, zoom);
        draw(g);
        Gdiplus::Graphics out(dc); out.DrawImage(&buf, 0, 0);
      }
      EndPaint(h, &ps); return 0;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
  }
  return DefWindowProc(h, m, wp, lp);
}
int WINAPI WinMain(HINSTANCE inst, HINSTANCE, LPSTR, int show) {
  wchar_t path[MAX_PATH]; GetModuleFileName(nullptr, path, MAX_PATH);
  std::wstring dir(path); SetCurrentDirectory(dir.substr(0, dir.find_last_of(L'\\')).c_str());
  SetProcessDPIAware();
  Gdiplus::GdiplusStartupInput in; ULONG_PTR token; Gdiplus::GdiplusStartup(&token, &in, nullptr);
  logo = Gdiplus::Image::FromFile(L"assets\\logo.png");
  icon = Gdiplus::Image::FromFile(L"assets\\icon.png");
  WNDCLASS wc = {}; wc.lpfnWndProc = proc; wc.hInstance = inst; wc.lpszClassName = L"Gametra";
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW); wc.hIcon = LoadIcon(inst, MAKEINTRESOURCE(1));
  RegisterClass(&wc);
  wnd = CreateWindow(L"Gametra", L"GAMETRA", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1280, 840, nullptr, nullptr, inst, nullptr);
  ShowWindow(wnd, show);
  MSG msg;
  while (GetMessage(&msg, nullptr, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
  return 0;
}
