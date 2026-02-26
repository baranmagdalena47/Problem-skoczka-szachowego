
/***************************************************************
 * Name:      Problem_skoczka_szachowegoMain.h
 * Purpose:   Defines Application Frame
 * Author:     ()
 * Created:   2024-12-13
 * Copyright:  ()
 * License:
 **************************************************************/

#ifndef PROBLEM_SKOCZKA_SZACHOWEGOMAIN_H
#define PROBLEM_SKOCZKA_SZACHOWEGOMAIN_H
#include <map>
#include <chrono>
#include <winsock2.h>
#include <windows.h>

//(*Headers(Problem_skoczka_szachowegoDialog)
#include <wx/bmpbuttn.h>
#include <wx/button.h>
#include <wx/dialog.h>
#include <wx/radiobox.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/timer.h>
//*)

#undef _
#define _(s) wxString::FromUTF8(s)

class Problem_skoczka_szachowegoDialog: public wxDialog
{
    public:

        Problem_skoczka_szachowegoDialog(wxWindow* parent,wxWindowID id = -1);
        virtual ~Problem_skoczka_szachowegoDialog();

    private:

        //(*Handlers(Problem_skoczka_szachowegoDialog)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void OnBitmapButton1Click(wxCommandEvent& event);
        void OnTimer1Trigger(wxTimerEvent& event);
        void OnButton1Click(wxCommandEvent& event);
        void OnButton2Click(wxCommandEvent& event);
        //*)

        //(*Identifiers(Problem_skoczka_szachowegoDialog)
        static const long ID_RADIOBOX1;
        static const long ID_BUTTON1;
        static const long ID_BUTTON2;
        static const long ID_BITMAPBUTTON1;
        static const long ID_STATICTEXT1;
        static const long ID_TIMER1;
        //*)

        //(*Declarations(Problem_skoczka_szachowegoDialog)
        wxBitmapButton* BitmapButton1;
        wxButton* Button1;
        wxButton* Button2;
        wxRadioBox* RadioBox1;
        wxStaticText* StaticText1;
        wxTimer Timer1;
        //*)

        void InitializeGame();              // Inicjalizacja gry
        void MoveKnight(int nr);            // Przesunięcie skoczka
        void UpdatePossibleMoves(int nr);   // Aktualizacja możliwych ruchów
        void CheckGameState();              // Sprawdzanie stanu gry
        void UpdateVisitedImages(int currentPosition);

        DECLARE_EVENT_TABLE()

        int gameMode; // 0 = Legacy, 1 = Competitive
        int score;    // Punkty gracza
        int revisitCount; // Liczba odwiedzonych pól więcej niż raz
        int startingPosition; // Startowe pole w trybie Competitive
        wxBitmapButton* pola[64];
        bool odwiedzone_pola[64]; // Nowy wektor do śledzenia odwiedzonych pól
        bool przykladnosc;

        int przyklad[63] = {
        10, 4, 14, 31, 46, 63, 53,
        47, 62, 52, 58, 48, 33, 16, 1,
        11, 5, 15, 21, 6, 23, 38, 55,
        61, 51, 57, 40, 25, 8, 2, 17,
        32, 42, 59, 49, 34, 24, 9, 3,
        18, 12, 27, 44, 29, 19, 36, 26,
        41, 56, 50, 35, 20, 30, 13, 7,
        22, 28, 43, 37, 54, 39, 45, 60};

        std::map<int,int> id2nr;

        int stan_pola[64];

        std::chrono::time_point<std::chrono::high_resolution_clock>time_point;

        wxBitmap rysunki[5];
};

#endif // PROBLEM_SKOCZKA_SZACHOWEGOMAIN_H

