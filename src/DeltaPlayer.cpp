#include <wx/wx.h>

class MyApp : public wxApp {
public:
    bool OnInit() override;
};

class MyFrame : public wxFrame {
public:
    MyFrame(const wxString& title);
};

IMPLEMENT_APP(MyApp)

bool MyApp::OnInit(){

    MyFrame *frame = new MyFrame("Hello, World!");
    frame->Show(true);
    return true;
}

MyFrame::MyFrame(const wxString& title) : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(300, 300)) {
    wxPanel *panel = new wxPanel(this, wxID_ANY);
    wxStaticText *text = new wxStaticText(panel, wxID_ANY, "Hello, World!(2)", wxPoint(150, 130));

    wxIcon icon;
    icon.LoadFile(wxT("IMG/delta.xpm"));
    SetIcon(icon);
}
