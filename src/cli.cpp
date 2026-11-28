#include "cli.h"

#include <QTextStream>

QString Cli::usage() {
    return QStringLiteral(
               "Usage: %1 [FILE]\n"
               "\n"
               "Shows FILE, a Markdown file, the way GitHub shows it, and follows it as\n"
               "it changes. %2 is a graphical app and keeps running until its\n"
               "window is closed.\n"
               "\n"
               "Options:\n"
               "  -h, --help     Show this message and exit\n"
               "  -v, --version  Show the version and exit\n")
        .arg(QLatin1String(command), QLatin1String(displayName));
}

std::optional<int> Cli::handleArguments(const QStringList &arguments, const QString &version) {
    if (arguments.size() < 2)
        return std::nullopt;

    const QString &first = arguments.at(1);
    if (first == QLatin1String("-h") || first == QLatin1String("--help")) {
        QTextStream(stdout) << usage();
        return 0;
    }
    if (first == QLatin1String("-v") || first == QLatin1String("--version")) {
        QTextStream(stdout) << QStringLiteral("%1 %2\n").arg(QLatin1String(command), version);
        return 0;
    }

    return std::nullopt;
}

std::optional<int> Cli::handleArguments(int argc, char *argv[], const QString &version) {
    QStringList arguments;
    arguments.reserve(argc);
    for (int index = 0; index < argc; ++index)
        arguments.append(QString::fromLocal8Bit(argv[index]));

    return handleArguments(arguments, version);
}
