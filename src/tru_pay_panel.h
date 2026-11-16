#pragma once
// TRU_PAY_093_FINAL_03: navigation-only integration; no RPC calls or signing.
#include <QDesktopServices>
#include <QLabel>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>
namespace tru_pay_093 {
class Panel final : public QWidget {
public:
 explicit Panel(QWidget* parent=nullptr):QWidget(parent) {
  auto* layout=new QVBoxLayout(this);
  layout->setContentsMargins(20,20,20,20);
  layout->setSpacing(14);
  auto* title=new QLabel("TRU PAY — Merchant Checkout & Transfer Verification",this);
  QFont font=title->font();font.setPointSize(17);font.setBold(true);title->setFont(font);
  layout->addWidget(title);
  auto* description=new QLabel("Create shareable TRU invoices, QR payment requests and check a submitted transaction against the blockchain. Browser verification never accesses your wallet keys; payments are authorized separately in Toolbox.",this);
  description->setWordWrap(true);layout->addWidget(description);
  auto* open=new QPushButton("Launch TRU PAY Checkout ↗",this);
  open->setObjectName("toolboxPrimary");
  QObject::connect(open,&QPushButton::clicked,this,[]{QDesktopServices::openUrl(QUrl(QStringLiteral("https://tokenizedrealutility.com/pay/")));});
  layout->addWidget(open);
  auto* warning=new QLabel("TRU PAY verifies a submitted transaction against an address, amount and confirmations. It does not establish exclusive invoice settlement, authorize payment, or automatically fulfill merchant orders.",this);
  warning->setWordWrap(true);layout->addWidget(warning);
  layout->addStretch();
 }
};
}
