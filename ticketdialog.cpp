#include "ticketdialog.h"
#include "ui_ticketdialog.h"
#include <QMessageBox>
#include <QApplication>
#include <QStyle>

TicketDialog::TicketDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TicketDialog)
    , currentMode(Mode::View)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    ui->editButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_FileDialogDetailedView));
    ui->saveButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogSaveButton));
    ui->cancelButton->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogCancelButton));

    connect(ui->editButton, &QPushButton::clicked, this, &TicketDialog::onEditClicked);
    connect(ui->saveButton, &QPushButton::clicked, this, &TicketDialog::onSaveClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &TicketDialog::onCancelClicked);
    connect(ui->titleEdit, &QLineEdit::textChanged, this, &TicketDialog::onFormChanged);
    connect(ui->statusCombo, &QComboBox::currentTextChanged, this, &TicketDialog::onFormChanged);
    connect(ui->priorityCombo, &QComboBox::currentTextChanged, this, &TicketDialog::onFormChanged);
    connect(ui->assigneeEdit, &QLineEdit::textChanged, this, &TicketDialog::onFormChanged);
    connect(ui->descriptionEdit, &QPlainTextEdit::textChanged, this, &TicketDialog::onFormChanged);
}

TicketDialog::~TicketDialog()
{
    delete ui;
}

void TicketDialog::setMode(Mode mode)
{
    currentMode = mode;
    updateUiForMode();
    updateButtonsState();
    updateValidationUi();

    if (mode == Mode::New) {
        setWindowTitle(tr("New Ticket"));
        ui->titleEdit->clear();
        ui->statusCombo->setCurrentIndex(0);
        ui->priorityCombo->setCurrentIndex(0);
        ui->assigneeEdit->clear();
        ui->descriptionEdit->clear();
        currentTicket = Ticket();
        currentTicket.createdAt = QDateTime::currentDateTime();
    } else if (mode == Mode::Edit) {
        setWindowTitle(tr("Edit Ticket"));
    } else {
        setWindowTitle(tr("View Ticket"));
    }
}

void TicketDialog::setTicket(const Ticket &ticket)
{
    currentTicket = ticket;
    ui->titleEdit->setText(ticket.title);
    int idx = ui->statusCombo->findText(ticket.status);
    if (idx >= 0) ui->statusCombo->setCurrentIndex(idx);
    idx = ui->priorityCombo->findText(ticket.priority);
    if (idx >= 0) ui->priorityCombo->setCurrentIndex(idx);
    ui->assigneeEdit->setText("");
    ui->descriptionEdit->setPlainText("Sample description for demonstration.");
    updateButtonsState();
    updateValidationUi();
}

void TicketDialog::updateUiForMode()
{
    bool editable = (currentMode == Mode::Edit || currentMode == Mode::New);
    ui->titleEdit->setReadOnly(!editable);
    ui->statusCombo->setEnabled(editable);
    ui->priorityCombo->setEnabled(editable);
    ui->assigneeEdit->setReadOnly(!editable);
    ui->descriptionEdit->setReadOnly(!editable);

    ui->editButton->setVisible(currentMode == Mode::View);
    ui->saveButton->setVisible(editable);
    ui->cancelButton->setVisible(editable);
}

void TicketDialog::updateValidationUi()
{
    bool titleOk = isTitleValid();
    if (titleOk) {
        ui->titleEdit->setStyleSheet("");
        ui->titleErrorLabel->clear();
    } else {
        ui->titleEdit->setStyleSheet("border: 1px solid red;");
        ui->titleErrorLabel->setText(tr("Title cannot be empty."));
    }
    updateButtonsState();
}

void TicketDialog::updateButtonsState()
{
    bool editable = (currentMode == Mode::Edit || currentMode == Mode::New);
    ui->saveButton->setEnabled(editable && isFormValid());
}

bool TicketDialog::isTitleValid() const
{
    return !ui->titleEdit->text().trimmed().isEmpty();
}

bool TicketDialog::isFormValid() const
{
    return isTitleValid();
}

Ticket TicketDialog::collectTicket() const
{
    Ticket t = currentTicket;
    t.title = ui->titleEdit->text().trimmed();
    t.priority = ui->priorityCombo->currentText();
    t.status = ui->statusCombo->currentText();
    t.createdAt = currentTicket.createdAt;
    return t;
}

void TicketDialog::onFormChanged()
{
    updateValidationUi();
}

void TicketDialog::onEditClicked()
{
    setMode(Mode::Edit);
}

void TicketDialog::onSaveClicked()
{
    if (!isFormValid()) return;
    Ticket t = collectTicket();
    emit ticketSaved(t);
    if (currentMode == Mode::New) {
        close();
    } else {
        setMode(Mode::View);
    }
}

void TicketDialog::onCancelClicked()
{
    if (currentMode == Mode::New) {
        close();
    } else {
        setMode(Mode::View);
    }
}
