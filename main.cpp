#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDir>

class Calculator
{
public:
    double compute(double a, double b, QChar op)
    {
        if (op == '+')
            return a + b;
        if (op == '-')
            return a - b;
        if (op == '*')
            return a * b;
        if (op == '/') {
            if (b == 0)
                return 0;
            return a / b;
        }
        return b;
    }
};

class MessageWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MessageWindow(QWidget *parent = nullptr) : QMainWindow(parent)
    {
        setWindowTitle("Secret Messages");
        resize(480, 500);
        buildUi();
        loadMessages();
    }

private slots:
    void sendClicked()
    {
        QString text = textBox->text().trimmed();
        if (text == "")
            return;

        QString name = "Anonymous";
        if (!anonBox->isChecked() && nameBox->text().trimmed() != "")
            name = nameBox->text().trimmed();

        QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

        QString line = "[" + name + "] (" + time + "): " + text;
        if (replyingTo != "")
            line = "Reply to \"" + replyingTo + "\" -> " + line;

        QFile file(filePath());
        file.open(QIODevice::Append | QIODevice::Text);
        QTextStream stream(&file);
        stream << line << "\n";
        file.close();

        textBox->clear();
        replyingTo = "";
        replyLabel->clear();
        cancelReplyBtn->hide();

        loadMessages();
    }

    void replyClicked()
    {
        QListWidgetItem *item = list->currentItem();
        if (!item)
            return;

        QString snippet = item->text();
        if (snippet.length() > 25)
            snippet = snippet.left(25) + "...";

        replyingTo = snippet;
        replyLabel->setText("Replying to: " + snippet);
        cancelReplyBtn->show();
    }

    void cancelReplyClicked()
    {
        replyingTo = "";
        replyLabel->clear();
        cancelReplyBtn->hide();
    }

private:
    void buildUi()
    {
        QWidget *central = new QWidget(this);
        setCentralWidget(central);
        QVBoxLayout *layout = new QVBoxLayout(central);

        list = new QListWidget(central);
        layout->addWidget(list);

        QPushButton *replyBtn = new QPushButton("Reply", central);
        layout->addWidget(replyBtn);
        connect(replyBtn, &QPushButton::clicked, this, &MessageWindow::replyClicked);

        replyLabel = new QLabel(central);
        layout->addWidget(replyLabel);

        cancelReplyBtn = new QPushButton("Cancel Reply", central);
        cancelReplyBtn->hide();
        layout->addWidget(cancelReplyBtn);
        connect(cancelReplyBtn, &QPushButton::clicked, this, &MessageWindow::cancelReplyClicked);

        QHBoxLayout *nameRow = new QHBoxLayout();
        nameBox = new QLineEdit(central);
        nameBox->setPlaceholderText("Your name");
        anonBox = new QCheckBox("Send as Anonymous", central);
        nameRow->addWidget(nameBox);
        nameRow->addWidget(anonBox);
        layout->addLayout(nameRow);
        connect(anonBox, &QCheckBox::toggled, nameBox, &QLineEdit::setDisabled);

        QHBoxLayout *sendRow = new QHBoxLayout();
        textBox = new QLineEdit(central);
        textBox->setPlaceholderText("Type your secret message...");
        QPushButton *sendBtn = new QPushButton("Send", central);
        sendRow->addWidget(textBox);
        sendRow->addWidget(sendBtn);
        layout->addLayout(sendRow);
        connect(sendBtn, &QPushButton::clicked, this, &MessageWindow::sendClicked);
    }

    QString filePath()
    {
        return QDir::currentPath() + "/messages.txt";
    }

    void loadMessages()
    {
        list->clear();

        QFile file(filePath());
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return;

        QTextStream stream(&file);
        while (!stream.atEnd()) {
            QString line = stream.readLine();
            if (line.trimmed() != "")
                list->addItem(line);
        }
        file.close();
    }

    QListWidget *list;
    QLineEdit *nameBox;
    QCheckBox *anonBox;
    QLineEdit *textBox;
    QLabel *replyLabel;
    QPushButton *cancelReplyBtn;
    QString replyingTo;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr)
        : QMainWindow(parent), firstNumber(0), op(' '), waitingForSecond(false), nineCount(0)
    {
        setWindowTitle("Calculator");
        resize(300, 450);
        buildUi();
    }

private slots:
    void digitClicked()
    {
        QPushButton *btn = qobject_cast<QPushButton *>(sender());
        QString digit = btn->text();

        if (digit == "9")
            nineCount++;
        else
            nineCount = 0;

        if (nineCount == 5) {
            nineCount = 0;
            openMessages();
            return;
        }

        if (waitingForSecond) {
            display->setText(digit);
            waitingForSecond = false;
        } else if (display->text() == "0") {
            display->setText(digit);
        } else {
            display->setText(display->text() + digit);
        }
    }

    void operatorClicked()
    {
        QPushButton *btn = qobject_cast<QPushButton *>(sender());
        firstNumber = display->text().toDouble();
        op = btn->text().at(0);
        waitingForSecond = true;
        nineCount = 0;
    }

    void equalsClicked()
    {
        double secondNumber = display->text().toDouble();
        double result = calc.compute(firstNumber, secondNumber, op);

        history->insertItem(0, QString::number(firstNumber) + " " + op + " "
                             + QString::number(secondNumber) + " = " + QString::number(result));

        display->setText(QString::number(result));
        waitingForSecond = true;
        nineCount = 0;
    }

    void clearClicked()
    {
        display->setText("0");
        firstNumber = 0;
        op = ' ';
        waitingForSecond = false;
        nineCount = 0;
    }

private:
    void buildUi()
    {
        QWidget *central = new QWidget(this);
        setCentralWidget(central);
        QVBoxLayout *mainLayout = new QVBoxLayout(central);

        history = new QListWidget(central);
        history->setMaximumHeight(100);
        mainLayout->addWidget(history);

        display = new QLineEdit(central);
        display->setText("0");
        display->setReadOnly(true);
        display->setAlignment(Qt::AlignRight);
        mainLayout->addWidget(display);

        QGridLayout *grid = new QGridLayout();
        mainLayout->addLayout(grid);

        QString labels[16] = {
            "7", "8", "9", "/",
            "4", "5", "6", "*",
            "1", "2", "3", "-",
            "C", "0", "=", "+"
        };

        int row = 0, col = 0;
        for (int i = 0; i < 16; i++) {
            QPushButton *btn = new QPushButton(labels[i], central);
            btn->setMinimumHeight(50);
            grid->addWidget(btn, row, col);

            if (labels[i] == "C")
                connect(btn, &QPushButton::clicked, this, &MainWindow::clearClicked);
            else if (labels[i] == "=")
                connect(btn, &QPushButton::clicked, this, &MainWindow::equalsClicked);
            else if (labels[i] == "+" || labels[i] == "-" || labels[i] == "*" || labels[i] == "/")
                connect(btn, &QPushButton::clicked, this, &MainWindow::operatorClicked);
            else
                connect(btn, &QPushButton::clicked, this, &MainWindow::digitClicked);

            col++;
            if (col == 4) { col = 0; row++; }
        }
    }

    QString makeCode(QString text)
    {
        long total = 0;
        for (int i = 0; i < text.length(); i++)
            total = total + text.at(i).unicode();
        return QString::number(total);
    }

    void openMessages()
    {
        QString passFile = QDir::currentPath() + "/password.txt";

        if (!QFile::exists(passFile)) {
            QString newPass = QInputDialog::getText(this, "Set Password", "Choose a password:", QLineEdit::Password);
            if (newPass.isEmpty())
                return;

            QFile file(passFile);
            file.open(QIODevice::WriteOnly | QIODevice::Text);
            QTextStream stream(&file);
            stream << makeCode(newPass);
            file.close();

            QMessageBox::information(this, "Secret Messages", "Password saved.");
        }

        int tries = 0;
        while (tries < 3) {
            bool ok;
            QString typedPass = QInputDialog::getText(this, "Password", "Enter password:", QLineEdit::Password, "", &ok);
            if (!ok)
                return;

            QFile file(passFile);
            file.open(QIODevice::ReadOnly | QIODevice::Text);
            QTextStream stream(&file);
            QString saved = stream.readAll();
            file.close();

            if (saved == makeCode(typedPass)) {
                MessageWindow *w = new MessageWindow();
                w->setAttribute(Qt::WA_DeleteOnClose);
                w->show();
                return;
            }

            tries++;
            QMessageBox::warning(this, "Password", "Wrong password. " + QString::number(3 - tries) + " tries left.");
        }
    }

    QLineEdit *display;
    QListWidget *history;

    Calculator calc;
    double firstNumber;
    QChar op;
    bool waitingForSecond;
    int nineCount;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}

#include "main.moc"
