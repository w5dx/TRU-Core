#pragma once
// TRU_TICKETS_093_01: Launch-only native panel, no wallet calls or key access.
#include <QDesktopServices>
#include <QFont>
#include <QLabel>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>
namespace tru_tickets_093 {
class Panel final : public QWidget {
public:
 explicit Panel(QWidget* parent=nullptr):QWidget(parent) {
  auto* layout=new QVBoxLayout(this);
  layout->setContentsMargins(20,20,20,20);layout->setSpacing(14);
  auto* title=new QLabel("TRU TICKETS — Digital Event Admission",this);
  QFont font=title->font();font.setPointSize(17);font.setBold(true);title->setFont(font);
  layout->addWidget(title);
  auto* description=new QLabel("Create event admissions, share ticket QR codes, and securely check in guests using a standalone TRU web application. Ticket credentials and gate access are managed by the admission service; Toolbox keys remain private.",this);
  description->setWordWrap(true);layout->addWidget(description);
  auto* button=new QPushButton("Launch TRU TICKETS ↗",this);
  button->setObjectName("toolboxPrimary");
  QObject::connect(button,&QPushButton::clicked,this,[]{QDesktopServices::openUrl(QUrl(QStringLiteral("https://tokenizedrealutility.com/tickets/")));});
  layout->addWidget(button);
  auto* note=new QLabel("Admission records are currently off-chain. This pilot does not mint NFTs or verify ownership on-chain. Online server access is required for check-in.",this);
  note->setWordWrap(true);layout->addWidget(note);layout->addStretch();
 }
};
}
