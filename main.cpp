// Haiku To-Do List - a minimal native Haiku GUI application
// Demonstrates BApplication / BWindow / BView / BMessage usage (Interface Kit + Application Kit)
// Tasks are persisted to a plain text file on BFS so they survive between runs.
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
#include <File.h>
#include <FindDirectory.h>
#include <Path.h>
#include <Directory.h>

const uint32 MSG_ADD_TASK    = 'adtk';
const uint32 MSG_REMOVE_TASK = 'rmtk';

// Tasks are saved one per line in a plain text file under the user's
// settings directory, e.g. /boot/home/config/settings/Haiku-ToDo/tasks.txt
const char* kSettingsDirName = "Haiku-ToDo";
const char* kTasksFileName   = "tasks.txt";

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

		LoadTasks();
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
					SaveTasks();
				}
				break;
			}
			case MSG_REMOVE_TASK:
			{
				int32 index = fListView->CurrentSelection();
				if (index >= 0) {
					delete fListView->RemoveItem(index);
					UpdateStatus();
					SaveTasks();
				}
				break;
			}
			default:
				BWindow::MessageReceived(message);
		}
	}

	bool QuitRequested()
	{
		SaveTasks();
		return BWindow::QuitRequested();
	}

private:
	// Builds /boot/home/config/settings/Haiku-ToDo/tasks.txt, creating the
	// Haiku-ToDo subdirectory the first time the app runs.
	bool GetTasksFilePath(BPath& path)
	{
		if (find_directory(B_USER_SETTINGS_DIRECTORY, &path) != B_OK)
			return false;
		if (path.Append(kSettingsDirName) != B_OK)
			return false;
		create_directory(path.Path(), 0755);
		if (path.Append(kTasksFileName) != B_OK)
			return false;
		return true;
	}

	void SaveTasks()
	{
		BPath path;
		if (!GetTasksFilePath(path))
			return;

		BFile file(path.Path(), B_WRITE_ONLY | B_CREATE_FILE | B_ERASE_FILE);
		if (file.InitCheck() != B_OK)
			return;

		for (int32 i = 0; i < fListView->CountItems(); i++) {
			BStringItem* item = static_cast<BStringItem*>(fListView->ItemAt(i));
			BString line(item->Text());
			line << "\n";
			file.Write(line.String(), line.Length());
		}
	}

	void LoadTasks()
	{
		BPath path;
		if (!GetTasksFilePath(path))
			return;

		BFile file(path.Path(), B_READ_ONLY);
		if (file.InitCheck() != B_OK)
			return; // no saved tasks yet (first run)

		off_t size = 0;
		file.GetSize(&size);
		if (size <= 0)
			return;

		char* buffer = new char[size + 1];
		ssize_t read = file.Read(buffer, size);
		buffer[read > 0 ? read : 0] = '\0';

		BString contents(buffer);
		delete[] buffer;

		int32 start = 0;
		while (start < contents.Length()) {
			int32 newline = contents.FindFirst('\n', start);
			if (newline < 0)
				newline = contents.Length();
			BString line;
			contents.CopyInto(line, start, newline - start);
			if (line.Length() > 0)
				fListView->AddItem(new BStringItem(line));
			start = newline + 1;
		}
	}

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
