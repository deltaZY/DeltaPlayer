#include <wx/wx.h>

class MyApp : public wxApp {
public:
    bool OnInit() override;
};

class MyFrame : public wxFrame {
public:
    MyFrame(const wxString& title);
    void Quit(wxCommandEvent & event);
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

    wxButton *button = new wxButton(panel, wxID_EXIT, wxT("QUIT"), wxPoint(100, 100));
    Connect(wxID_EXIT, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(MyFrame::Quit));
    button->SetFocus();
}

void MyFrame::Quit(wxCommandEvent & WXUNUSED(event)) {
    Close(true);
}
