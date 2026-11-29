// Haiku To-Do List — a minimal native Haiku GUI application
// Demonstrates BApplication / BWindow / BView / BMessage usage (Interface Kit + Application Kit)
//
// Build:   make
// Run:     ./TodoApp

#include <Application.h>
#include <Window.h>
#include <View.h>
#include <Button.h>
#include <TextControl.h>
#include <ListView.h>
#include <StringItem.h>
#include <StringView.h>
#include <ScrollView.h>
#include <LayoutBuilder.h>
#include <Message.h>

const uint32 MSG_ADD_TASK    = 'adtk';
const uint32 MSG_REMOVE_TASK = 'rmtk';

class TodoWindow : public BWindow {
public:
	TodoWindow()
		:
		BWindow(BRect(100, 100, 480, 480), "Haiku To-Do List",
			B_TITLED_WINDOW, B_QUIT_ON_WINDOW_CLOSE)
	{
		fInput = new BTextControl("input", "Task:", "", new BMessage(MSG_ADD_TASK));
		fAddButton = new BButton("add", "Add", new BMessage(MSG_ADD_TASK));

		fListView = new BListView("tasks");
		BScrollView* scroll = new BScrollView("scroll", fListView,
			0, false, true);

		fStatus = new BStringView("status", "0 pending tasks");

		BLayoutBuilder::Group<>(this, B_VERTICAL, 8)
			.SetInsets(10)
			.AddGroup(B_HORIZONTAL)
				.Add(fInput)
				.Add(fAddButton)
			.End()
			.Add(scroll)
			.Add(fStatus)
			.End();

		fListView->SetInvocationMessage(new BMessage(MSG_REMOVE_TASK));
		fListView->SetTarget(this);
		fInput->SetTarget(this);
		fAddButton->SetTarget(this);

		UpdateStatus();
	}

	void MessageReceived(BMessage* message)
	{
		switch (message->what) {
			case MSG_ADD_TASK:
			{
				BString text(fInput->Text());
				if (text.Length() > 0) {
					fListView->AddItem(new BStringItem(text));
					fInput->SetText("");
					UpdateStatus();
				}
				break;
			}
			case MSG_REMOVE_TASK:
			{
				int32 index = fListView->CurrentSelection();
				if (index >= 0) {
					delete fListView->RemoveItem(index);
					UpdateStatus();
				}
				break;
			}
			default:
				BWindow::MessageReceived(message);
		}
	}

private:
	void UpdateStatus()
	{
		BString text;
		text.SetToFormat("%d pending task(s)", (int)fListView->CountItems());
		fStatus->SetText(text.String());
	}

	BTextControl* fInput;
	BButton*      fAddButton;
	BListView*    fListView;
	BStringView*  fStatus;
};

class TodoApplication : public BApplication {
public:
	TodoApplication() : BApplication("application/x-vnd.Haiku-TodoApp")
	{
		TodoWindow* window = new TodoWindow();
		window->Show();
	}
};

int main()
{
	TodoApplication app;
	app.Run();
	return 0;
}
