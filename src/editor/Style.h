#pragma once
#include <QApplication>
#include <QPalette>
#include <QTranslator>
#include <QLibraryInfo>

namespace {
constexpr auto applicationStyle = R"(
QWidget { font-size: 13px; }
QTabWidget::pane { background: #202633; border: 1px solid #52627a; }
QTabBar::tab { padding: 8px 14px; background: #151d2a; color: #d9e4f6; }
QTabBar::tab:hover { background: #364b67; }
QTabBar::tab:selected { background: #345783; border-bottom: 2px solid #90c2ff; color: white; }
QTabBar::tab:disabled, QCheckBox:disabled, QLabel:disabled { color: #adbbce; }
QCheckBox::indicator:unchecked, QListView::indicator:unchecked {
    width: 12px; height: 12px; border: 1px solid #93a9c6; border-radius: 2px; background: #151d2a;
}
QCheckBox::indicator:unchecked:hover, QListView::indicator:unchecked:hover { border-color: #c7e2ff; background: #345783; }
QCheckBox::indicator:unchecked:disabled, QListView::indicator:unchecked:disabled { border-color: #687b96; background: #252e3f; }
QCheckBox:hover:enabled { color: #b8dcff; }
QListView { background: #151d2a; alternate-background-color: #202c40; color: #edf3ff;
    selection-background-color: #345783; selection-color: white; border: 1px solid #52627a; }
QListView::item:hover { background: #304663; }
QListView::item:selected { background: #345783; color: white; }
QListView:disabled, QListView::item:disabled { background: #242f40; color: #bac7d9; }
QPushButton:checked { background: #345783; color: white; }
QAbstractSpinBox { min-height: 28px; }
QAbstractSpinBox:disabled { color: #bac7d9; }
QDialog { background: #202633; }
QFileDialog QAbstractItemView, QFileDialog QComboBox, QFileDialog QHeaderView::section {
    background: #161c27; alternate-background-color: #252e3f; color: #e2e7f2;
    selection-background-color: #365f96; selection-color: white;
}
QFileDialog QToolButton:hover { background: #365f96; }
QDialog QLabel { background: transparent; }
QDialog QLineEdit, QPushButton {
    border: 1px solid #65758e; border-radius: 4px; padding: 6px 10px;
}
QInputDialog QComboBox, QInputDialog QComboBox QAbstractItemView { background:#252e3f; color:white; }
QDialog QLineEdit {
    background: #161c27; selection-background-color: #365f96; selection-color: white;
}
QPushButton { background: #303d53; padding: 5px 9px; }
QDialog QPushButton { min-width: 60px; }
QPushButton:default { background: #345783; color: white; }
QPushButton:hover { background: #426595; }
QPushButton:pressed { background: #253f62; }
QDialog QLineEdit:focus, QPushButton:focus { border-color: #90c2ff; }
QDialog QLineEdit:disabled, QPushButton:disabled {
    background: #252e3f; border-color: #414d60; color: #aab9cd;
}
QDialog QLabel:disabled { color: #aab9cd; }
QDialog QComboBox, QDialog QPlainTextEdit, QDialog QTextEdit,
QDialog QComboBox QAbstractItemView, QDialog QComboBox QAbstractItemView::item {
    background-color: #151d2a; alternate-background-color: #202c40; color: #edf3ff;
    selection-background-color: #35619c; selection-color: #ffffff;
    border: 1px solid #697d99; border-radius: 4px; padding: 5px;
}
QDialog QComboBox QAbstractItemView::item { border: none; padding: 5px 8px; }
QDialog QComboBox QAbstractItemView::item:selected, QDialog QComboBox QAbstractItemView::item:hover {
    background: #365f96; color: white;
}
QDialog QComboBox:focus, QDialog QPlainTextEdit:focus, QDialog QTextEdit:focus { border-color: #91caff; }
QDialog QComboBox:disabled, QDialog QPlainTextEdit:disabled, QDialog QTextEdit:disabled { background: #242f40; color: #bac7d9; border-color: #46556b; }
QDialog QLabel, QMessageBox QLabel { color: #edf3ff; }
QDialog QLabel:disabled { color: #b4c3d9; }
QMenu { background-color: #171f2c; color: #edf3ff; }
QMenu::item:selected { background-color: #365f96; color: white; }
)";
}

namespace en {
inline void applyEditorTheme(QApplication& app){
    // Use Qt-painted controls so native light surfaces cannot override the palette.
    app.setStyle("Fusion");
    QPalette p;
    auto color=[&](QPalette::ColorRole role,const char* hex){p.setColor(role,QColor(hex));};
    color(QPalette::Window,"#202633");
    color(QPalette::Base,"#151d2a");
    color(QPalette::AlternateBase,"#252e3f");
    color(QPalette::Button,"#303d53");
    color(QPalette::ToolTipBase,"#303d53");
    color(QPalette::ToolTipText,"#edf3ff");
    color(QPalette::Mid,"#61738d");
    color(QPalette::Dark,"#52627a");
    color(QPalette::Light,"#8799b4");
    color(QPalette::Highlight,"#345783");
    color(QPalette::HighlightedText,"#ffffff");
    color(QPalette::PlaceholderText,"#aab9cd");
    color(QPalette::Link,"#90c2ff");
    for(auto role:{QPalette::WindowText,QPalette::Text,QPalette::ButtonText}){
        color(role,"#edf3ff");
        p.setColor(QPalette::Disabled,role,QColor("#b4c3d9"));
    }
    app.setPalette(p);
    app.setStyleSheet(applicationStyle);
    auto spanish=new QTranslator(&app);
    if(spanish->load("qtbase_es",app.applicationDirPath()+"/translations")||
       spanish->load("qtbase_es",QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        app.installTranslator(spanish);
}
}
