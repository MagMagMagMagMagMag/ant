#include <iostream>
#include <wx/wx.h>
#include "ant.h"
#include <vector>
#include <utility>
int steps = 0;

class App : public wxApp
{
public:
    bool OnInit() override
    {
        window = new wxFrame(
            nullptr,
            wxID_ANY,
            "Langton's Ant",
            wxDefaultPosition,
            wxSize(800, 600),
            wxDEFAULT_FRAME_STYLE | wxFULL_REPAINT_ON_RESIZE
        );

        window->Bind(wxEVT_CLOSE_WINDOW, &App::exit, this);
        
        auto* speed = new wxSlider(window, wxID_ANY, 10, 1, 50);
        auto* layout = new wxBoxSizer(wxVERTICAL);
        steptxt = new wxStaticText(window, wxID_ANY, "Steps : 0");
        steptxt->SetForegroundColour(*wxBLACK);
        layout->Add(speed, 0);
        layout->Add(steptxt, 0, wxALIGN_CENTER_HORIZONTAL);

        window->SetBackgroundColour(*wxWHITE);
        window->Bind(wxEVT_PAINT, &App::antdraw, this);
        window->SetSizer(layout);
        speed->Bind(wxEVT_SLIDER, &App::movespeed, this);

        window->Show();

        tick.SetOwner(this);
        Bind(wxEVT_TIMER, &App::step, this, tick.GetId());
        tick.Start(50 / speed->GetValue());

        return true;
    }
private:
    wxTimer tick;
    position antPos{0, 0};
    wxFrame* window = nullptr;
    wxStaticText* steptxt = nullptr;
    std::vector<std::pair<int, int>> black;

    void antdraw(wxPaintEvent& event)
    {
        wxPaintDC dot(window);
        dot.Clear();
        dot.SetPen(*wxTRANSPARENT_PEN);
        dot.SetBrush(*wxBLACK_BRUSH);

        const wxSize size = window->GetClientSize();
        const int scale = 2;
        for (std::size_t i = 0; i<black.size(); i++)
        {
            const int x = (size.x/2)+ black[i].first * scale;
            const int y = (size.y/2) - black[i].second * scale;
            dot.DrawRectangle(x -(scale/2), y -(scale/2), scale, scale);
        }
    }

    void movespeed(wxCommandEvent& event)
    {
        if (event.GetInt() == 1)
        {
            tick.Stop();
            return;
        }
        tick.Start(50 / event.GetInt()); //1000 = 1s
    }

    void step(wxTimerEvent& event)
    {
        position pos = antPos;
        if(steps == 0) antPos = ant(0);
        else antPos = ant(1);
        if(antPos.iswhite)
        {
            black.push_back({pos.x, pos.y});
        }
        else
        {
            for(std::size_t i = 0; i<black.size(); i++)
            {
                if(black[i].first == pos.x && black[i].second == pos.y)
                {
                    black.erase(black.begin() + i);
                    break;
                }
            }
        }
        //std::cout << antPos.x << " , " << antPos.y << "\n";
        steps++;
        steptxt->SetLabel(wxString::Format("Steps: %d", steps));
        window->Refresh();
    }

    void exit(wxCloseEvent& event)
    {
        tick.Stop();
        event.Skip();
        std::cout << "exit";
    }
};

wxIMPLEMENT_APP(App);