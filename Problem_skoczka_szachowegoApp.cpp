/***************************************************************
 * Name:      Problem_skoczka_szachowegoApp.cpp
 * Purpose:   Code for Application Class
 * Author:     ()
 * Created:   2024-12-13
 * Copyright:  ()
 * License:
 **************************************************************/

#include "Problem_skoczka_szachowegoApp.h"

//(*AppHeaders
#include "Problem_skoczka_szachowegoMain.h"
#include <wx/image.h>
//*)

IMPLEMENT_APP(Problem_skoczka_szachowegoApp);

bool Problem_skoczka_szachowegoApp::OnInit()
{
    //(*AppInitialize
    bool wxsOK = true;
    wxInitAllImageHandlers();
    if ( wxsOK )
    {
    	Problem_skoczka_szachowegoDialog Dlg(0);
    	SetTopWindow(&Dlg);
    	Dlg.ShowModal();
    	wxsOK = false;
    }
    //*)
    return wxsOK;

}
