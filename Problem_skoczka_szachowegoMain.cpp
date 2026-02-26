
/***************************************************************
 * Name:      Problem_skoczka_szachowegoMain.cpp
 * Purpose:   Code for Application Frame
 * Author:     ()
 * Created:   2024-12-13
 * Copyright:  ()
 * License:
 **************************************************************/

#include "Problem_skoczka_szachowegoMain.h"
#include <wx/msgdlg.h>
#include <winsock2.h>
#include <windows.h>


//(*InternalHeaders(Problem_skoczka_szachowegoDialog)
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/intl.h>
#include <wx/string.h>
//*)

#undef _
#define _(s) wxString::FromUTF8(s)

//helper functions
enum wxbuildinfoformat {
    short_f, long_f };

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f )
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif

#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

//(*IdInit(Problem_skoczka_szachowegoDialog)
const long Problem_skoczka_szachowegoDialog::ID_RADIOBOX1 = wxNewId();
const long Problem_skoczka_szachowegoDialog::ID_BUTTON1 = wxNewId();
const long Problem_skoczka_szachowegoDialog::ID_BUTTON2 = wxNewId();
const long Problem_skoczka_szachowegoDialog::ID_BITMAPBUTTON1 = wxNewId();
const long Problem_skoczka_szachowegoDialog::ID_STATICTEXT1 = wxNewId();
const long Problem_skoczka_szachowegoDialog::ID_TIMER1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(Problem_skoczka_szachowegoDialog,wxDialog)
    //(*EventTable(Problem_skoczka_szachowegoDialog)
    //*)
END_EVENT_TABLE()

Problem_skoczka_szachowegoDialog::Problem_skoczka_szachowegoDialog(wxWindow* parent,wxWindowID id)
{
    //(*Initialize(Problem_skoczka_szachowegoDialog)
    wxFlexGridSizer* FlexGridSizer1;
    wxFlexGridSizer* FlexGridSizer2;
    wxFlexGridSizer* FlexGridSizer3;
    wxGridSizer* GridSizer1;

    Create(parent, id, _("Problem Skoczka Szachowego"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE, _T("id"));
    FlexGridSizer1 = new wxFlexGridSizer(3, 1, 0, 0);
    FlexGridSizer2 = new wxFlexGridSizer(0, 3, 0, 0);
    wxString __wxRadioBoxChoices_1[2] =
    {
    	_("Legacy"),
    	_("Competitive")
    };
    RadioBox1 = new wxRadioBox(this, ID_RADIOBOX1, _("wybierz tryb gry"), wxDefaultPosition, wxDefaultSize, 2, __wxRadioBoxChoices_1, 1, 0, wxDefaultValidator, _T("ID_RADIOBOX1"));
    FlexGridSizer2->Add(RadioBox1, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    Button1 = new wxButton(this, ID_BUTTON1, _("nowa gra"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
    FlexGridSizer2->Add(Button1, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    Button2 = new wxButton(this, ID_BUTTON2, _("przykładowe przejście"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
    FlexGridSizer2->Add(Button2, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    FlexGridSizer1->Add(FlexGridSizer2, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    GridSizer1 = new wxGridSizer(8, 8, -10, -10);
    BitmapButton1 = new wxBitmapButton(this, ID_BITMAPBUTTON1, wxBitmap(wxImage(_T("pusty.png"))), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW, wxDefaultValidator, _T("ID_BITMAPBUTTON1"));
    GridSizer1->Add(BitmapButton1, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    FlexGridSizer1->Add(GridSizer1, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    FlexGridSizer3 = new wxFlexGridSizer(0, 3, 0, 0);
    StaticText1 = new wxStaticText(this, ID_STATICTEXT1, _("9999.9"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT1"));
    FlexGridSizer3->Add(StaticText1, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    FlexGridSizer1->Add(FlexGridSizer3, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    SetSizer(FlexGridSizer1);
    Timer1.SetOwner(this, ID_TIMER1);
    FlexGridSizer1->Fit(this);
    FlexGridSizer1->SetSizeHints(this);

    Connect(ID_BUTTON1,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&Problem_skoczka_szachowegoDialog::OnButton1Click);
    Connect(ID_BUTTON2,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&Problem_skoczka_szachowegoDialog::OnButton2Click);
    Connect(ID_BITMAPBUTTON1,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&Problem_skoczka_szachowegoDialog::OnBitmapButton1Click);
    Connect(ID_TIMER1,wxEVT_TIMER,(wxObjectEventFunction)&Problem_skoczka_szachowegoDialog::OnTimer1Trigger);
    //*)

    gameMode = 0;
    przykladnosc=false;

    rysunki[0]=wxBitmap(wxImage(_T("pusty.png")));
    rysunki[1]=wxBitmap(wxImage(_T("kon.png")));
    rysunki[2]=wxBitmap(wxImage(_T("moze_byc.png")));
    rysunki[3]=wxBitmap(wxImage(_T("juz_byl.png")));
    rysunki[4]=wxBitmap(wxImage(_T("moze_byc_ale_juz_byl.png")));

    pola[0] = BitmapButton1;
    for (int i=1; i<64; i++){
        pola[i] = new wxBitmapButton(this, wxNewId(), wxBitmap(wxImage(_T("pusty.png"))), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW, wxDefaultValidator, _T("ID_BITMAPBUTTON1"));
        GridSizer1->Add(pola[i], 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 0);
        Connect(pola[i]->GetId() ,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&Problem_skoczka_szachowegoDialog::OnBitmapButton1Click);
}
    for (int i=0; i<64; i++){
        id2nr[ pola[i]->GetId() ] = i;
    }


    time_point = std::chrono::high_resolution_clock::now();
    srand(time(nullptr));

    InitializeGame();
    SetIcon(wxICON(aaaa));

}

void Problem_skoczka_szachowegoDialog::InitializeGame()
{
    for (int i = 0; i < 64; i++) {
        stan_pola[i] = 0;       // Reset wszystkich pól
        odwiedzone_pola[i] = false; // Reset nowego wektora
        pola[i]->SetBitmap(rysunki[0]);
    }

    if (gameMode == 0) { // Legacy
        startingPosition = 0; // Start w lewym górnym rogu
    } else { // Competitive
        startingPosition = rand() % 64; // Losowe pole startowe
    }

    stan_pola[startingPosition] = 1; // Skoczek startuje na polu
    odwiedzone_pola[startingPosition] = true; // Oznacz pole jako odwiedzone
    pola[startingPosition]->SetBitmap(rysunki[1]);
    UpdatePossibleMoves(startingPosition);

    // Resetowanie czasu i uruchomienie timer'a
    time_point = std::chrono::high_resolution_clock::now();
    Timer1.Start(20);  // Startujemy timer z interwałem 20 ms
    revisitCount = 0;    // Reset liczby ponownych odwiedzin
}





void Problem_skoczka_szachowegoDialog::MoveKnight(int nr)
{
    if (gameMode == 1) { // Tryb COMPETITIVE
        if (odwiedzone_pola[nr]) { // Skoczek wszedł na pole już odwiedzone
            revisitCount++; // Zwiększamy licznik odwiedzin
        }
    }

    // Oznacz poprzednie pole skoczka jako odwiedzone (dla obu trybów)
    for (int i = 0; i < 64; i++) {
        if (stan_pola[i] == 1) { // Poprzednie pole skoczka
            stan_pola[i] = 3; // Oznacz pole jako odwiedzone
            odwiedzone_pola[i] = true;

            // W trybie Legacy przywracamy puste pola, w Competitive - nic nie zmieniamy tutaj
            if (gameMode == 0) {
                pola[i]->SetBitmap(rysunki[3]); // X, bo już był a to jest tryb Legacy
            }
            break;
        }
    }

    // Aktualizuj nową pozycję skoczka
    stan_pola[nr] = 1;              // Skoczek jest na nowym polu
    pola[nr]->SetBitmap(rysunki[1]); // Obrazek skoczka

    // Aktualizuj dostępne ruchy i sprawdź stan gry
    UpdatePossibleMoves(nr);
    if(gameMode==1){
                if (odwiedzone_pola[nr]) { // Skoczek wszedł na pole już odwiedzone

            // Ustaw obrazki "X" dla wszystkich odwiedzonych pól (oprócz pola skoczka)
            for (int i = 0; i < 64; i++) {
                if (odwiedzone_pola[i] && stan_pola[i] != 1) { // Nie zmieniaj pola, gdzie stoi skoczek
                    pola[i]->SetBitmap(rysunki[3]); // Obrazek "X"
                }
            }
        }
        else { // Skoczek wszedł na nowe pole
            // Przywróć puste obrazki dla wszystkich pól odwiedzonych wcześniej
            for (int i = 0; i < 64; i++) {
                if (odwiedzone_pola[i] && stan_pola[i] != 1) { // Nie zmieniaj pola skoczka
                    pola[i]->SetBitmap(rysunki[0]); // Obrazek pustego pola
                }
            }
        }
        for (int i = 0; i < 64; i++) {
            if (stan_pola[i] == 2) {
                    pola[i]->SetBitmap(rysunki[2]);
                }
                if (odwiedzone_pola[nr]){
                if(stan_pola[i]==2&&odwiedzone_pola[i]==true){
                    pola[i]->SetBitmap(rysunki[4]);
                }
                }
            }
    }
    odwiedzone_pola[nr] = true;     // Oznacz pole jako odwiedzone
    CheckGameState();
}






void Problem_skoczka_szachowegoDialog::UpdateVisitedImages(int currentPosition)
{
    for (int i = 0; i < 64; i++) {
        if (stan_pola[i] == 3 && i != currentPosition) { // Odwiedzone pole, ale nie tam gdzie stoi skoczek
            if (gameMode == 0) { // Legacy mode
                pola[i]->SetBitmap(rysunki[3]); // Ustaw obrazek "X" dla odwiedzonego pola
            } else if (gameMode == 1) { // Competitive mode
                pola[i]->SetBitmap(rysunki[3]); // Oznacz pole jako odwiedzone
            }
        }
    }
}


void Problem_skoczka_szachowegoDialog::UpdatePossibleMoves(int nr)
{
    // Czyszczenie poprzednich możliwych ruchów
    for (int i = 0; i < 64; i++) {
        if (stan_pola[i] == 2) { // Jeśli pole było możliwe do ruchu
            stan_pola[i] = (stan_pola[i] == 3) ? 3 : 0; // Zostaw odwiedzone lub zmień na puste
            pola[i]->SetBitmap((stan_pola[i] == 3) ? rysunki[3] : rysunki[0]); // Domyślnie pusty
        }
    }

    // Lista ruchów skoczka
    int moves[8][2] = {{2, 1}, {1, 2}, {-1, 2}, {-2, 1}, {-2, -1}, {-1, -2}, {1, -2}, {2, -1}};
    int row = nr / 8;
    int col = nr % 8;

    for (auto move : moves) {
        int newRow = row + move[0];
        int newCol = col + move[1];
        int newNr = newRow * 8 + newCol;

        // Sprawdź, czy ruch jest w granicach planszy
        if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8) {
            if (stan_pola[newNr] == 0 || (gameMode == 1 && stan_pola[newNr] == 3)) {
                stan_pola[newNr] = 2; // Pole dostępne do ruchu
                pola[newNr]->SetBitmap(rysunki[2]); // Ustaw obrazek możliwego ruchu
            }
        }
    }
}




void Problem_skoczka_szachowegoDialog::CheckGameState()
{
    bool allVisited = true;

    // Sprawdzenie, czy wszystkie pola są odwiedzone
    for (int i = 0; i < 64; i++) {
        if (!odwiedzone_pola[i]) { // Jeśli pole nie zostało odwiedzone
            allVisited = false;
            break;
        }
    }

    if (allVisited) { // Wszystkie pola odwiedzone
            Timer1.Stop(); // Zatrzymaj timer
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(endTime - time_point).count();

        if (przykladnosc){
                wxString message = wxString::Format(
                _("To było przykładowe rozwiązanie!")
            );
            wxMessageBox(message," ");

        }
        else if (gameMode == 1) { // Competitive
            int finalScore = score - duration - (revisitCount * 10);

            wxString message = wxString::Format(
                _("Gratulacje! Odwiedziłeś wszystkie pola.\nCzas: %lld sekund\nWynik: %d"),
                duration, finalScore
            );
            wxMessageBox(message," ");
        } else { // Legacy
            wxString message = wxString::Format(
                _("Gratulacje! Odwiedziłeś wszystkie pola.\nCzas: %lld sekund"),
                duration
            );
            wxMessageBox(message," ");
        }

        InitializeGame(); // Nowa gra
        return;
    }

    // Sprawdzenie braku ruchów tylko w trybie Legacy
    if (gameMode == 0) {
        bool possibleMove = false;
        for (int i = 0; i < 64; i++) {
            if (stan_pola[i] == 2) { // Możliwy ruch
                possibleMove = true;
                break;
            }
        }

        if (!possibleMove) {
            auto endTime = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::seconds>(endTime - time_point).count();

            wxString message = wxString::Format(
                _("Przegrałeś! Nie możesz się już ruszyć.\nCzas: %lld sekund"),
                duration
            );
            wxMessageBox(message," ",wxICON_ERROR);
            InitializeGame(); // Nowa gra
        }
    }
}








Problem_skoczka_szachowegoDialog::~Problem_skoczka_szachowegoDialog()
{
    //(*Destroy(Problem_skoczka_szachowegoDialog)
    //*)
}

void Problem_skoczka_szachowegoDialog::OnQuit(wxCommandEvent& event)
{
    Close();
}

void Problem_skoczka_szachowegoDialog::OnAbout(wxCommandEvent& event)
{
    wxString msg = wxbuildinfo(long_f);
    wxMessageBox(msg, _("Welcome to..."));
}

void Problem_skoczka_szachowegoDialog::OnBitmapButton1Click(wxCommandEvent& event)
{
    int nr = id2nr[event.GetId()];

    // Pozwól na ruch na pole, jeśli stan to 2 (możliwe) lub 3 (odwiedzone) w trybie Competitive
    if (stan_pola[nr] != 2 && !(gameMode == 1 && stan_pola[nr] == 3)) {
        wxMessageBox(_("Nie możesz tu postawić skoczka.")," ",wxICON_ERROR);
        return;
    }

    // Przenieś skoczka na nowe pole
    MoveKnight(nr);
}


void Problem_skoczka_szachowegoDialog::OnTimer1Trigger(wxTimerEvent& event)
{
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(currentTime - time_point).count();

    wxString formattedTime = wxString::Format("%lld", elapsedTime); // Konwersja na string
    StaticText1->SetLabel(formattedTime); // Aktualizacja etykiety StaticText1
}


void Problem_skoczka_szachowegoDialog::OnButton1Click(wxCommandEvent& event)
{
    if (RadioBox1->GetSelection() == 0) { // Legacy
        gameMode = 0;
    } else { // Competitive
        gameMode = 1;
    }

    score = 1000;         // Reset punktacji
    revisitCount = 0;     // Reset liczby powtórnych odwiedzin

    // Wyświetlenie odpowiedniej nazwy trybu
    wxString modeName = (gameMode == 0) ? _("Legacy") : _("Competitive");
    wxMessageBox(wxString::Format("Tryb gry: %s", modeName)," ");

    InitializeGame();     // Nowa gra
}


void Problem_skoczka_szachowegoDialog::OnButton2Click(wxCommandEvent& event)
{
przykladnosc=true;
int answer = wxMessageBox(wxString::FromUTF8("Czy chcesz zobaczyć przykładowe rozwiązanie problemu skoczka szachowego?"), wxString::FromUTF8("Przykładowe rozwiązanie"),
                          wxYES_NO);
    if(answer == wxYES){
        int pom[63];
        gameMode = 0;
        InitializeGame();
        for(int i=0;i<63;i++){
            for(int i=0;i<63;i++){
                pom[i]=stan_pola[i];
            }
            Sleep(1000);
            MoveKnight(przyklad[i]);
            for(int j=0;j<63;j++){
                    if(stan_pola[j]!=pom[j]){
            pola[j]->Refresh();
            pola[j]->Update();}}
        }
        przykladnosc=false;
        InitializeGame();
    }else{
    przykladnosc=false;
}
}

