#pragma once

#include <QString>
#include <QStringList>
#include <optional>

// Command line handling that runs before the GUI starts, so `omaread-md --help`
// and `omaread-md --version` answer in the terminal instead of opening a window.
namespace Cli {

// The installed name: the command, omaread-md.desktop, the icon and the
// window's Wayland app_id. It is not "omaread", which is another app's name
// (a book reader), so the two can be installed side by side.
inline constexpr char command[] = "omaread-md";

// The name the app shows: in the launcher, the window title and the
// shortcuts window.
inline constexpr char displayName[] = "Omaread Markdown";

QString usage();

// The exit code main should return when the arguments are answered without
// starting the app, or nothing when Omaread should open as usual. Anything
// else, Qt's own options included, is left for the app.
std::optional<int> handleArguments(const QStringList &arguments, const QString &version);
std::optional<int> handleArguments(int argc, char *argv[], const QString &version);

}
