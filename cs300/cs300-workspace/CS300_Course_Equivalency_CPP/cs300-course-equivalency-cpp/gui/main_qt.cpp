#include "EquivalencyRepository.hpp"
#include "SearchService.hpp"

#include <QApplication>
#include <QComboBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

#include <exception>
#include <memory>
#include <string>
#include <vector>

#ifndef COURSE_EQ_DEFAULT_CSV
#define COURSE_EQ_DEFAULT_CSV "data/course_equivalencies.csv"
#endif

namespace {
QString qs(const std::string& s) { return QString::fromStdString(s); }

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(const SearchService& service) : service_(service) {
        setWindowTitle("Multi-Institution Course Equivalency Search");
        resize(1170, 720);
        auto* center = new QWidget(this);
        auto* layout = new QVBoxLayout(center);
        auto* controls = new QHBoxLayout;

        search_ = new QLineEdit;
        search_->setPlaceholderText("Course code or keyword (e.g. MATH& 151 / calculus)");
        mode_ = new QComboBox;
        mode_->addItems({"Transfer course", "Receiving course", "Keyword"});
        institution_ = new QComboBox;
        institution_->addItem("All institutions");
        for (const auto& school : service_.institutions()) institution_->addItem(qs(school));
        auto* searchButton = new QPushButton("Search");
        auto* resetButton = new QPushButton("Show all");
        controls->addWidget(new QLabel("Search:"));
        controls->addWidget(search_, 3);
        controls->addWidget(mode_);
        controls->addWidget(institution_);
        controls->addWidget(searchButton);
        controls->addWidget(resetButton);
        layout->addLayout(controls);

        table_ = new QTableWidget(0, 7, center);
        table_->setHorizontalHeaderLabels({"Transfer institution", "Transfer course",
            "Receiving institution", "Equivalent course", "Comments", "Begin date", "End date"});
        table_->setSortingEnabled(true);
        table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table_->setSelectionBehavior(QAbstractItemView::SelectRows);
        table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
        table_->horizontalHeader()->setStretchLastSection(true);
        table_->setColumnWidth(0, 175);
        table_->setColumnWidth(1, 230);
        table_->setColumnWidth(2, 160);
        table_->setColumnWidth(3, 230);
        table_->setColumnWidth(4, 200);
        layout->addWidget(table_);

        status_ = new QLabel;
        layout->addWidget(status_);
        setCentralWidget(center);
        connect(searchButton, &QPushButton::clicked, this, [this]() { performSearch(); });
        connect(search_, &QLineEdit::returnPressed, this, [this]() { performSearch(); });
        connect(resetButton, &QPushButton::clicked, this, [this]() {
            search_->clear();
            performSearch();
        });
        connect(institution_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) { performSearch(); });
        refresh(service_.findAll());
    }
private:
    const SearchService& service_;
    QLineEdit* search_ = nullptr;
    QComboBox* mode_ = nullptr;
    QComboBox* institution_ = nullptr;
    QTableWidget* table_ = nullptr;
    QLabel* status_ = nullptr;

    void performSearch() {
        const auto m = mode_->currentIndex();
        const auto mode = m == 0 ? SearchMode::TransferCourse :
                          m == 1 ? SearchMode::EquivalentCourse : SearchMode::Keyword;
        const std::string school = institution_->currentIndex() == 0 ? "" :
                                   institution_->currentText().toStdString();
        refresh(service_.search(search_->text().toStdString(), mode, school));
    }
    void refresh(const std::vector<std::size_t>& ids) {
        table_->setSortingEnabled(false);
        table_->setRowCount(static_cast<int>(ids.size()));
        for (int row = 0; row < static_cast<int>(ids.size()); ++row) {
            const auto& r = service_.at(ids[static_cast<std::size_t>(row)]);
            const std::vector<std::string> cells = {
                institutionName(r.transferInstitution), r.transferCourse,
                institutionName(r.receiveInstitution), r.equivalentCourse,
                r.comments, r.beginDate, r.endDate
            };
            for (int col = 0; col < static_cast<int>(cells.size()); ++col)
                table_->setItem(row, col, new QTableWidgetItem(qs(cells[static_cast<std::size_t>(col)])));
        }
        table_->setSortingEnabled(true);
        status_->setText(QString("Showing %1 of %2 records. Equivalencies are directional; verify official transfer decisions.")
                         .arg(static_cast<int>(ids.size())).arg(static_cast<int>(service_.count())));
    }
};
} // namespace

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    try {
        EquivalencyRepository repository;
        if (argc > 1) {
            for (int i = 1; i < argc; ++i) repository.loadFile(argv[i]);
        } else repository.loadFile(COURSE_EQ_DEFAULT_CSV);
        // Keep repository + service alive as long as the window exists.
        SearchService service(repository.findAll());
        MainWindow window(service);
        window.show();
        return app.exec();
    } catch (const std::exception& ex) {
        QMessageBox::critical(nullptr, "CSV error", QString::fromStdString(ex.what()));
        return 1;
    }
}
