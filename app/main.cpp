#include <QApplication>
#include <QDoubleValidator>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

#include <array>
#include <cmath>
#include <limits>

namespace {

QLabel *makeLabel(const QString &text, QWidget *parent = nullptr) {
    auto *label = new QLabel(text, parent);
    label->setObjectName("mutedLabel");
    return label;
}

class ElectricityWindow final : public QMainWindow {
public:
    ElectricityWindow() {
        setWindowTitle("Electricity Prediction");
        setMinimumSize(760, 620);
        resize(860, 700);
        setStyleSheet(R"(
            QMainWindow, QWidget#page { background: #f4f7fb; color: #17243a; }
            QWidget#page { font-family: "Segoe UI", sans-serif; font-size: 14px; }
            QLabel#eyebrow { color: #217a70; font-size: 12px; font-weight: 700; letter-spacing: 1px; }
            QLabel#title { color: #14253d; font-size: 30px; font-weight: 700; }
            QLabel#mutedLabel { color: #65738a; }
            QFrame#card { background: white; border: 1px solid #e2e9f1; border-radius: 14px; }
            QLineEdit { background: #fbfcfe; color: #17243a; border: 1px solid #d5deea; border-radius: 7px; padding: 10px 12px; min-height: 22px; }
            QLineEdit:focus { border: 2px solid #24877b; }
            QPushButton { background: #e8eef5; color: #263750; border: 0; border-radius: 8px; padding: 12px 18px; font-weight: 600; }
            QPushButton:hover { background: #dce6f0; }
            QPushButton#primary { background: #187f73; color: white; }
            QPushButton#primary:hover { background: #126c62; }
            QPushButton:disabled { background: #a8c7c2; color: #f5fbfa; }
        )");

        auto *root = new QWidget(this);
        root->setObjectName("page");
        auto *outer = new QVBoxLayout(root);
        outer->setContentsMargins(42, 34, 42, 34);
        outer->setSpacing(22);

        auto *header = new QVBoxLayout;
        auto *eyebrow = new QLabel("HOUSEHOLD ENERGY");
        eyebrow->setObjectName("eyebrow");
        auto *title = new QLabel("Electricity Prediction");
        title->setObjectName("title");
        auto *subtitle = makeLabel("Estimate average household power use for the next hour.");
        header->addWidget(eyebrow);
        header->addWidget(title);
        header->addWidget(subtitle);
        outer->addLayout(header);

        pages_ = new QStackedWidget;
        pages_->addWidget(makeHomePage());
        pages_->addWidget(makeInputPage());
        outer->addWidget(pages_, 1);
        setCentralWidget(root);
        network_ = new QNetworkAccessManager(this);
    }

private:
    QWidget *makeCard() {
        auto *card = new QFrame;
        card->setObjectName("card");
        return card;
    }

    QWidget *makeHomePage() {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 8, 0, 0);
        layout->setSpacing(18);

        auto *card = makeCard();
        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(28, 26, 28, 26);
        cardLayout->setSpacing(12);
        auto *sectionTitle = new QLabel("Next hour forecast");
        sectionTitle->setStyleSheet("font-size: 18px; font-weight: 700;");
        resultLabel_ = new QLabel("Add recent readings and the time you want to predict.");
        resultLabel_->setWordWrap(true);
        resultLabel_->setStyleSheet("font-size: 17px; color: #344660; padding: 8px 0;");
        statusLabel_ = makeLabel("");
        statusLabel_->setWordWrap(true);
        cardLayout->addWidget(sectionTitle);
        cardLayout->addWidget(resultLabel_);
        cardLayout->addWidget(statusLabel_);
        layout->addWidget(card);

        auto *buttons = new QHBoxLayout;
        auto *edit = new QPushButton("Edit inputs");
        auto *predict = new QPushButton("Predict");
        predict->setObjectName("primary");
        buttons->addWidget(edit);
        buttons->addWidget(predict);
        layout->addLayout(buttons);
        layout->addStretch();
        QObject::connect(edit, &QPushButton::clicked, this, [this] {
            statusLabel_->clear();
            pages_->setCurrentIndex(1);
        });
        QObject::connect(predict, &QPushButton::clicked, this, [this] { submitPrediction(false); });
        return page;
    }

    QWidget *makeInputPage() {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 8, 0, 0);

        auto *card = makeCard();
        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(28, 24, 28, 24);
        cardLayout->setSpacing(16);
        auto *sectionTitle = new QLabel("Prediction inputs");
        sectionTitle->setStyleSheet("font-size: 18px; font-weight: 700;");
        cardLayout->addWidget(sectionTitle);
        auto *grid = new QGridLayout;
        grid->setHorizontalSpacing(22);
        grid->setVerticalSpacing(14);

        const std::array<QString, 7> names{{
            "Current power (kW)", "Previous hour (kW)", "Same hour yesterday (kW)",
            "Rolling 24 hour mean (kW)", "Prediction hour (0–23)",
            "Weekday (Mon=0, Sun=6)", "Month (1–12)"}};
        const std::array<QString, 7> hints{{
            "Average power in the current hour", "Average power in the hour before",
            "Power at this time yesterday", "Mean of the 24 hours before now",
            "Hour being predicted, in 24-hour time", "Day for the hour being predicted",
            "Month for the hour being predicted"}};
        for (int i = 0; i < 7; ++i) {
            auto *field = new QLineEdit;
            field->setPlaceholderText(i < 4 ? "e.g. 0.65" : "Enter a whole number");
            if (i < 4) {
                auto *validator = new QDoubleValidator(0.0, std::numeric_limits<double>::max(), 100, field);
                validator->setNotation(QDoubleValidator::StandardNotation);
                field->setValidator(validator);
            } else {
                int low = i == 6 ? 1 : 0;
                int high = i == 4 ? 23 : (i == 5 ? 6 : 12);
                field->setValidator(new QIntValidator(low, high, field));
            }
            fields_[static_cast<std::size_t>(i)] = field;
            auto *box = new QVBoxLayout;
            box->setSpacing(5);
            box->addWidget(makeLabel(names[static_cast<std::size_t>(i)]));
            box->addWidget(field);
            box->addWidget(makeLabel(hints[static_cast<std::size_t>(i)]));
            grid->addLayout(box, i / 2, i % 2);
        }
        grid->setColumnStretch(0, 1);
        grid->setColumnStretch(1, 1);
        cardLayout->addLayout(grid);
        cardLayout->addWidget(makeLabel("Power readings are in kW. Use Monday = 0 through Sunday = 6."));
        formStatusLabel_ = makeLabel("");
        formStatusLabel_->setWordWrap(true);
        cardLayout->addWidget(formStatusLabel_);
        layout->addWidget(card);

        auto *buttons = new QHBoxLayout;
        auto *back = new QPushButton("Back");
        auto *predict = new QPushButton("Predict");
        predict->setObjectName("primary");
        buttons->addWidget(back);
        buttons->addStretch();
        buttons->addWidget(predict);
        layout->addLayout(buttons);
        layout->addStretch();
        QObject::connect(back, &QPushButton::clicked, this, [this] {
            formStatusLabel_->clear();
            pages_->setCurrentIndex(0);
        });
        QObject::connect(predict, &QPushButton::clicked, this, [this] { submitPrediction(true); });
        return page;
    }

    bool collectInput(QJsonObject &input) {
        const std::array<QString, 7> keys{{"current_power", "previous_hour_power",
            "same_hour_yesterday", "rolling_mean_24h", "hour", "day_of_week", "month"}};
        for (int i = 0; i < 7; ++i) {
            const QString value = fields_[static_cast<std::size_t>(i)]->text();
            if (value.isEmpty()) {
                showError("Please fill in all seven inputs.");
                fields_[static_cast<std::size_t>(i)]->setFocus();
                return false;
            }
            bool ok = false;
            if (i < 4) {
                const double number = value.toDouble(&ok);
                if (ok && std::isfinite(number) && number >= 0.0)
                    input.insert(keys[static_cast<std::size_t>(i)], number);
                else
                    ok = false;
            } else {
                const int number = value.toInt(&ok);
                const int low = i == 6 ? 1 : 0;
                const int high = i == 4 ? 23 : (i == 5 ? 6 : 12);
                ok = ok && number >= low && number <= high;
                if (ok) input.insert(keys[static_cast<std::size_t>(i)], number);
            }
            if (!ok) {
                showError(i < 4 ? "Power values must be non-negative numbers."
                                : "Hour must be 0–23, weekday 0–6, and month 1–12.");
                fields_[static_cast<std::size_t>(i)]->setFocus();
                return false;
            }
        }
        return true;
    }

    void showError(const QString &message) {
        auto *label = pages_->currentIndex() == 1 ? formStatusLabel_ : statusLabel_;
        label->setStyleSheet("color: #b42318; font-weight: 600;");
        label->setText(message);
    }

    void submitPrediction(bool returnToHome) {
        QJsonObject input;
        if (!collectInput(input)) return;
        auto *label = returnToHome ? formStatusLabel_ : statusLabel_;
        label->setStyleSheet("color: #65738a;");
        label->setText("Contacting the prediction service…");
        QNetworkRequest request(QUrl("http://127.0.0.1:8000/predict"));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        auto *reply = network_->post(request, QJsonDocument(input).toJson(QJsonDocument::Compact));
        QObject::connect(reply, &QNetworkReply::finished, this, [this, reply, label, returnToHome] {
            const QByteArray body = reply->readAll();
            if (reply->error() != QNetworkReply::NoError) {
                label->setStyleSheet("color: #b42318; font-weight: 600;");
                label->setText("Could not reach the prediction service. Start the API and try again.");
                reply->deleteLater();
                return;
            }
            const QJsonDocument document = QJsonDocument::fromJson(body);
            const QJsonValue prediction = document.object().value("predicted_consumption");
            if (!document.isObject() || !prediction.isDouble() || !std::isfinite(prediction.toDouble())) {
                label->setStyleSheet("color: #b42318; font-weight: 600;");
                label->setText("The prediction service returned an invalid response.");
                reply->deleteLater();
                return;
            }
            resultLabel_->setText(QString("Next hour average power: %1 kW")
                .arg(prediction.toDouble(), 0, 'f', 4));
            resultLabel_->setStyleSheet("font-size: 23px; font-weight: 700; color: #187f73; padding: 8px 0;");
            statusLabel_->setStyleSheet("color: #187f73;");
            statusLabel_->setText("Prediction complete.");
            if (returnToHome) pages_->setCurrentIndex(0);
            reply->deleteLater();
        });
    }

    QStackedWidget *pages_ = nullptr;
    QNetworkAccessManager *network_ = nullptr;
    std::array<QLineEdit *, 7> fields_{};
    QLabel *resultLabel_ = nullptr;
    QLabel *statusLabel_ = nullptr;
    QLabel *formStatusLabel_ = nullptr;
};

} // namespace

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ElectricityWindow window;
    window.show();
    return app.exec();
}
