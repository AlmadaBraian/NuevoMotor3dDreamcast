#pragma once

namespace {
constexpr auto applicationStyle = R"(
QWidget { color: #e2e7f2; font-size: 13px; }
QDialog { background: #202633; }
QDialog QLabel { background: transparent; }
QDialog QLineEdit, QDialog QPushButton {
    border: 1px solid #65758e; border-radius: 4px; padding: 6px 10px;
}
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
)";
}
