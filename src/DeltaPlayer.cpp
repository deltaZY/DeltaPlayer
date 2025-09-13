#include <wx/wx.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>

//主函数
class MyApp : public wxApp {
public:
    bool OnInit() override;
};

class MyFrame : public wxFrame {
public:
    MyFrame(const wxString& title);
    void Quit(wxCommandEvent & event); //退出
    void changText(wxCommandEvent & event); //改变文本
private:
    wxStaticText *text; //文本变量
    bool textChange = false; //判断文本是否修改的变量
    wxMenuBar *menubar; //菜单
    wxMenu *file; //菜单其中一个项
};

IMPLEMENT_APP(MyApp)

bool MyApp::OnInit(){

    MyFrame *frame = new MyFrame("DeltaPlayer");
    frame->Show(true);
    return true;
}

MyFrame::MyFrame(const wxString& title) : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(500, 500)) {
    wxPanel *panel = new wxPanel(this, wxID_ANY);
    text = new wxStaticText(panel, wxID_ANY, wxString::FromUTF8("未修改文本"), wxPoint(150, 130));

    //获取图片路径
    wxString exePath = wxStandardPaths::Get().GetExecutablePath();
    wxFileName exeFileName(exePath);
    wxString appDir = exeFileName.GetPath();
    wxString iconDir = appDir + "/IMG";
    wxFileName iconFile(iconDir, "delta.xpm");
    wxString iconPath = iconFile.GetFullPath();

    //加载并显示图片
    wxIcon icon;
    icon.LoadFile(iconPath);
    SetIcon(icon);

    //退出按钮
    wxButton *button = new wxButton(panel, wxID_ANY, wxT("QUIT"), wxPoint(0, 80));
    button->Bind(wxEVT_BUTTON, &MyFrame::Quit, this);
    button->SetFocus();

    //文本改变按钮
    wxButton *button1 = new wxButton(panel, wxID_ANY, wxT("修改文本"), wxPoint(0, 120));
    button1->Bind(wxEVT_BUTTON, &MyFrame::changText, this);

    //菜单
    menubar = new wxMenuBar;
    file = new wxMenu;
    file->Append(wxID_EXIT, wxT("&QUIT"));
    file->Bind(wxEVT_MENU, &MyFrame::Quit, this);
    menubar->Append(file, wxT("&FILE"));
    SetMenuBar(menubar);
}

void MyFrame::Quit(wxCommandEvent & WXUNUSED(event)) {
    Close(true);
}

void MyFrame::changText(wxCommandEvent & WXUNUSED(event)) {
    if (!textChange) {
        //FromUTF8 将文本转换为UTF-8
        text->SetLabel(wxString::FromUTF8("文本已修改"));
        textChange = !textChange;
    } else {
        text->SetLabel(wxString::FromUTF8("未修改文本"));
        textChange = !textChange;
    }
}
