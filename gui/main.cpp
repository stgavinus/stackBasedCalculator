#include "infixToPostfix.h"
#include "postfixEvaluator.h"

#include <wx/wx.h>
#include <wx/dcbuffer.h>

#include <format>
#include <string>

/*
Note:
I am not used to writing gui's that are meant to work with c++ backend.
To keep it simple and save me hours of research and work I leveraged AI to help me write the GUI.
The alternative would have been to build an application in flutter (The only front end language
That I have much experience in) but that would have taken too long and been too heave for an
application of this size.
*/

namespace
{
    const wxColour kBackground(30, 30, 36);
    const wxColour kDisplayBackground(44, 44, 54);
    const wxColour kText(240, 240, 245);
    const wxColour kErrorText(255, 100, 100);
    const wxColour kKey(58, 58, 70);
    const wxColour kAccentKey(236, 134, 40);

    constexpr int kCornerRadius = 10;
    constexpr int kGap = 8;
    constexpr int kMargin = 14;
    constexpr int kButtonMinHeight = 40;
} // namespace

// A flat, self-drawn key. Native macOS buttons ignore custom size and color, so we paint our own.
class KeyButton : public wxPanel
{
public:
    KeyButton(wxWindow *parent, const wxString &label, const wxColour &color)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(-1, kButtonMinHeight)), label_(label), color_(color)
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetFont(GetFont().Scaled(1.4));
        Bind(wxEVT_PAINT, &KeyButton::onPaint, this);
        Bind(wxEVT_ENTER_WINDOW, [this](wxMouseEvent &)
             { setState(hovered); });
        Bind(wxEVT_LEAVE_WINDOW, [this](wxMouseEvent &)
             { setState(normal); });
        // A fast second click arrives as a double-click event; treat it as a normal press.
        Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent &)
             { setState(pressed); });
        Bind(wxEVT_LEFT_DCLICK, [this](wxMouseEvent &)
             { setState(pressed); });
        Bind(wxEVT_LEFT_UP, [this](wxMouseEvent &)
             {
            if (state_ == pressed)
            {
                setState(hovered);
                wxCommandEvent click(wxEVT_BUTTON, GetId());
                click.SetEventObject(this);
                ProcessWindowEvent(click);
            } });
    }

private:
    enum State
    {
        normal,
        hovered,
        pressed
    };

    void setState(State state)
    {
        state_ = state;
        Refresh();
    }

    void onPaint(wxPaintEvent &)
    {
        wxAutoBufferedPaintDC dc(this);
        dc.SetBackground(wxBrush(kBackground));
        dc.Clear();

        wxColour fill = color_;
        if (state_ == hovered)
            fill = color_.ChangeLightness(115);
        else if (state_ == pressed)
            fill = color_.ChangeLightness(85);

        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(fill));
        dc.DrawRoundedRectangle(GetClientRect(), kCornerRadius);

        dc.SetFont(GetFont());
        dc.SetTextForeground(kText);
        wxSize text = dc.GetTextExtent(label_);
        wxSize size = GetClientSize();
        dc.DrawText(label_, (size.x - text.x) / 2, (size.y - text.y) / 2);
    }

    wxString label_;
    wxColour color_;
    State state_ = normal;
};

class CalculatorFrame : public wxFrame
{
public:
    CalculatorFrame() : wxFrame(nullptr, wxID_ANY, "Stack-Based Calculator")
    {
        SetBackgroundColour(kBackground);
        wxBoxSizer *root = new wxBoxSizer(wxVERTICAL);

        // Display: the editable expression with the result underneath, both right-aligned.
        expression_ = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
                                     wxTE_RIGHT | wxTE_PROCESS_ENTER | wxBORDER_NONE);
        expression_->SetFont(expression_->GetFont().Scaled(1.8));
        expression_->SetBackgroundColour(kDisplayBackground);
        expression_->SetForegroundColour(kText);
        expression_->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &)
                          { evaluate(); });
        root->Add(expression_, 0, wxEXPAND | wxALL, kMargin);

        result_ = new wxStaticText(this, wxID_ANY, " ", wxDefaultPosition, wxDefaultSize,
                                   wxALIGN_RIGHT | wxST_ELLIPSIZE_END);
        result_->SetFont(result_->GetFont().Scaled(2.2).Bold());
        result_->SetForegroundColour(kText);
        root->Add(result_, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, kMargin);

        // Four equal columns of keys; the bottom row is built separately so "=" can be wider.
        wxGridSizer *grid = new wxGridSizer(4, kGap, kGap);
        const char *keys[] = {
            "C",
            "(",
            ")",
            "/",
            "7",
            "8",
            "9",
            "*",
            "4",
            "5",
            "6",
            "-",
            "1",
            "2",
            "3",
            "+",
            "0",
            ".",
            "^",
            "%",
        };
        for (const char *key : keys)
            grid->Add(makeKey(key), 1, wxEXPAND);
        root->Add(grid, 5, wxEXPAND | wxLEFT | wxRIGHT, kMargin);

        wxBoxSizer *bottom = new wxBoxSizer(wxHORIZONTAL);
        bottom->Add(makeKey("<"), 1, wxEXPAND | wxRIGHT, kGap);
        bottom->Add(makeKey("="), 3, wxEXPAND);
        root->Add(bottom, 1, wxEXPAND | wxALL, kMargin);

        SetSizer(root);
        SetClientSize(wxSize(360, 560));
        SetMinSize(wxSize(300, 480));
        expression_->SetFocus();
    }

private:
    wxWindow *makeKey(const char *label)
    {
        bool accent = std::string("+-*/^%=").find(label[0]) != std::string::npos;
        auto *button = new KeyButton(this, label, accent ? kAccentKey : kKey);
        button->Bind(wxEVT_BUTTON, [this, label](wxCommandEvent &)
                     { press(label[0]); });
        return button;
    }

    void press(char key)
    {
        switch (key)
        {
        case 'C':
            expression_->Clear();
            showResult("", false);
            break;
        case '<':
        {
            wxString text = expression_->GetValue();
            if (!text.empty())
                expression_->SetValue(text.RemoveLast());
            expression_->SetInsertionPointEnd();
            break;
        }
        case '=':
            evaluate();
            break;
        default:
            expression_->AppendText(wxString(1, key));
        }
        expression_->SetFocus();
    }

    void evaluate()
    {
        std::string infix = expression_->GetValue().ToStdString();
        if (infix.empty())
            return;
        try
        {
            double value = postFixEval(infixToPostfix(infix));
            showResult(std::format("{:.15g}", value), false);
        }
        catch (const std::exception &e)
        {
            showResult(e.what(), true);
        }
    }

    void showResult(const std::string &text, bool isError)
    {
        result_->SetLabel(text.empty() ? wxString(" ") : wxString::FromUTF8(text));
        result_->SetForegroundColour(isError ? kErrorText : kText);
        result_->Refresh();
    }

    wxTextCtrl *expression_;
    wxStaticText *result_;
};

class CalculatorApp : public wxApp
{
public:
    bool OnInit() override
    {
        (new CalculatorFrame())->Show();
        return true;
    }
};

wxIMPLEMENT_APP(CalculatorApp);
