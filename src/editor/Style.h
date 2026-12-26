#pragma once

namespace {
constexpr auto applicationStyle = R"(
QWidget { color: #e2e7f2; font-size: 13px; }
QDialog { background: #202633; }
QFileDialog QAbstractItemView, QFileDialog QComboBox, QFileDialog QHeaderView::section {
    background: #161c27; alternate-background-color: #252e3f; color: #e2e7f2;
    selection-background-color: #365f96; selection-color: white;
}
QFileDialog QToolButton:hover { background: #365f96; }
QDialog QLabel { background: transparent; }
QDialog QLineEdit, QDialog QPushButton {
    border: 1px solid #65758e; border-radius: 4px; padding: 6px 10px;
}
QInputDialog QComboBox, QInputDialog QComboBox QAbstractItemView { background:#252e3f; color:white; }
QDialog QLineEdit {
    background: #161c27; selection-background-color: #365f96; selection-color: white;
}
QDialog QPushButton { background: #303d53; min-width: 60px; }
QDialog QPushButton:default { background: #345783; color: white; }
QDialog QPushButton:hover { background: #426595; }
QDialog QPushButton:pressed { background: #253f62; }
QDialog QLineEdit:focus, QDialog QPushButton:focus { border-color: #90c2ff; }
QDialog QLineEdit:disabled, QDialog QPushButton:disabled {
    background: #252e3f; border-color: #414d60; color: #aab9cd;
}
QDialog QLabel:disabled { color: #aab9cd; }
QDialog QComboBox, QDialog QPlainTextEdit, QDialog QTextEdit, QDialog QDoubleSpinBox,
QDialog QComboBox QAbstractItemView, QDialog QComboBox QAbstractItemView::item {
    background-color: #151d2a; alternate-background-color: #202c40; color: #edf3ff;
    selection-background-color: #35619c; selection-color: #ffffff;
    border: 1px solid #697d99; border-radius: 4px; padding: 5px;
}
QDialog QComboBox QAbstractItemView::item { border: none; padding: 5px 8px; }
QDialog QComboBox QAbstractItemView::item:selected, QDialog QComboBox QAbstractItemView::item:hover {
    background: #365f96; color: white;
}
QDialog QComboBox:focus, QDialog QPlainTextEdit:focus, QDialog QTextEdit:focus,
QDialog QDoubleSpinBox:focus { border-color: #91caff; }
QDialog QComboBox:disabled, QDialog QPlainTextEdit:disabled, QDialog QTextEdit:disabled,
QDialog QDoubleSpinBox:disabled { background: #242f40; color: #bac7d9; border-color: #46556b; }
QDialog QLabel, QMessageBox QLabel { color: #edf3ff; }
QDialog QLabel:disabled { color: #b4c3d9; }
QMenu { background-color: #171f2c; color: #edf3ff; }
QMenu::item:selected { background-color: #365f96; color: white; }
)";
}
