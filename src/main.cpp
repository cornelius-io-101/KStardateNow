#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QDate>
#include <QDateTime>
#include <QIcon>
#include <QMessageBox>
#include <QtGlobal>

namespace {

bool isGregorianLeapYear(qint64 year) {
    return (year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0));
}

// Exact port of the hardened TNG stardate integer arithmetic
QString calculateTngStardate(const QDate &date) {
    const qint64 year = date.year();
    const qint64 doy  = date.dayOfYear(); // 1..366

    // When entering YYYY-MM-DD, 00:00:00 UTC is assumed (SECS_TODAY = 0)
    const qint64 secsYear    = (doy - 1) * 86400LL;
    const qint64 secsPerYear = isGregorianLeapYear(year) ? 31622400LL : 31536000LL;

    const qint64 base       = 41000LL * 1000LL;
    const qint64 yearOffset = (year - 1987LL) * 1000LL * 1000LL;

    // 64-bit integer division prevents overflows and floating-point drift
    const qint64 frac = (secsYear * 1000LL * 1000LL) / secsPerYear;

    const qint64 stardateScaled = base + yearOffset + frac;

    // Clean split for dates prior to 1987 as well (negative stardates)
    const qint64 integerPart = stardateScaled / 1000LL;
    const qint64 decimalPart = qAbs(stardateScaled % 1000LL);

    const QString sign = (stardateScaled < 0 && integerPart == 0) ? QStringLiteral("-") : QString();
    return QStringLiteral("%1%2.%3")
        .arg(sign)
        .arg(integerPart)
        .arg(decimalPart, 3, 10, QLatin1Char('0'));
}

} // namespace

class KStardateNowWindow : public QWidget {
public:
    explicit KStardateNowWindow(QWidget *parent = nullptr) : QWidget(parent) {
        setWindowTitle(QStringLiteral("KStardateNow"));
        setWindowIcon(QIcon(QStringLiteral(":/icons/kstardatenow.png")));
        setMinimumWidth(360);

        auto *mainLayout = new QVBoxLayout(this);
        auto *topRow     = new QHBoxLayout();

        // Left: input field in YYYY-MM-DD format (pre-filled with current UTC date)
        m_dateInput = new QLineEdit(this);
        m_dateInput->setPlaceholderText(QStringLiteral("YYYY-MM-DD"));
        m_dateInput->setText(QDateTime::currentDateTimeUtc().date().toString(Qt::ISODate));
        m_dateInput->setClearButtonEnabled(true);

        // Right: action button labeled "stardate"
        m_calcButton = new QPushButton(QStringLiteral("stardate"), this);
        m_calcButton->setDefault(true);

        topRow->addWidget(m_dateInput, 1);
        topRow->addWidget(m_calcButton);

        // Bottom: read-only output field displaying the calculated stardate
        m_outputField = new QLineEdit(this);
        m_outputField->setReadOnly(true);
        m_outputField->setPlaceholderText(QStringLiteral("Stardate (TNG)"));
        m_outputField->setAlignment(Qt::AlignCenter);

        QFont outFont = m_outputField->font();
        outFont.setBold(true);
        outFont.setPointSize(outFont.pointSize() + 3);
        m_outputField->setFont(outFont);

        mainLayout->addLayout(topRow);
        mainLayout->addWidget(m_outputField);

        connect(m_calcButton, &QPushButton::clicked, this, &KStardateNowWindow::onCalculate);
        connect(m_dateInput, &QLineEdit::returnPressed, this, &KStardateNowWindow::onCalculate);

        // Perform initial calculation on startup
        onCalculate();
    }

private:
    void onCalculate() {
        const QString raw = m_dateInput->text().trimmed();
        const QDate parsedDate = QDate::fromString(raw, QStringLiteral("yyyy-MM-dd"));

        if (!parsedDate.isValid()) {
            m_outputField->clear();
            QMessageBox::warning(
                this,
                QStringLiteral("Invalid Date"),
                QStringLiteral("Please enter a valid Gregorian date in YYYY-MM-DD format.")
            );
            m_dateInput->setFocus();
            m_dateInput->selectAll();
            return;
        }

        m_outputField->setText(calculateTngStardate(parsedDate));
    }

    QLineEdit   *m_dateInput   = nullptr;
    QPushButton *m_calcButton  = nullptr;
    QLineEdit   *m_outputField = nullptr;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("KStardateNow"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));
    app.setDesktopFileName(QStringLiteral("kstardatenow"));
    app.setWindowIcon(QIcon(QStringLiteral(":/icons/kstardatenow.png")));

    KStardateNowWindow window;
    window.show();

    return app.exec();
}
