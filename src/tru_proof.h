#pragma once
// TRU PROOF v1. Application-layer commitment; no consensus or storage changes.
#include "desktop_rpc.h"
#include "desktop_wallet_widget.h"
#include <QCryptographicHash>
#include <QFileDialog>
#include <QFileInfo>
#include <QJsonDocument>
#include <QLineEdit>
#include <QMessageBox>
#include <QPointer>
#include <QPushButton>
#include <QSaveFile>
#include <QTimer>
#include <QVBoxLayout>
#include <QLabel>
#include <QDesktopServices>
#include <QRegularExpression>
#include <memory>
#include <stdexcept>
namespace tru_proof {
inline bool digestValid(const QString& s) { return QRegularExpression("^[0-9a-f]{64}$").match(s).hasMatch(); }
inline QString script(const QString& digest) { if(!digestValid(digest)) throw std::runtime_error("Invalid SHA-256"); return "6a2a54525550524f4f46313a"+digest; }
struct Parsed { QString txid; QVector<QPair<quint64,QString>> outputs; };
inline Parsed parse(QString hex) {
    hex=hex.toLower();
    if(hex.isEmpty()||hex.size()>2097152||hex.size()%2||hex.contains(QRegularExpression("[^0-9a-f]"))) throw std::runtime_error("Invalid or oversized transaction");
    QByteArray b=QByteArray::fromHex(hex.toLatin1()), canonical; int p=0;
    auto take=[&](int n){if(n<0||n>b.size()-p)throw std::runtime_error("Truncated transaction");auto v=b.mid(p,n);p+=n;return v;};
    auto integer=[&](int n){auto v=take(n);quint64 x=0;for(int i=0;i<n;i++)x|=quint64(static_cast<unsigned char>(v[i]))<<(8*i);return x;};
    auto count=[&](){quint64 n=integer(1);if(n==253){n=integer(2);if(n<253)throw std::runtime_error("Noncanonical count");}else if(n>=254)throw std::runtime_error("Count exceeds proof reader limits");return int(n);};
    canonical+=take(4);int start=p, n=count();if(n<1||n>4096)throw std::runtime_error("Invalid input count");canonical+=b.mid(start,p-start);
    for(int i=0;i<n;i++){auto prev=take(32);if(prev==QByteArray(32,0))throw std::runtime_error("Coinbase is not a proof publication");canonical+=prev;canonical+=take(4);int len=count();take(len);canonical+=char(0);canonical+=take(4);}
    start=p;int out=count();if(out<1||out>4096)throw std::runtime_error("Invalid output count");Parsed result;
    for(int i=0;i<out;i++){auto amount=integer(8);int len=count();result.outputs.append(qMakePair(amount,QString(take(len).toHex())));}
    take(4);canonical+=b.mid(start,p-start);
    if(take(1)!=QByteArray(1,0)||p!=b.size())throw std::runtime_error("TRU PROOF v1 requires an exact metadata-free transaction");
    canonical+=char(0); result.txid=QString(QCryptographicHash::hash(QCryptographicHash::hash(canonical,QCryptographicHash::Sha256),QCryptographicHash::Sha256).toHex());return result;
}
inline QString verify(const QJsonObject& o,const QString& txid,const QString& digest) {
    if(!digestValid(txid)||!digestValid(digest))throw std::runtime_error("Choose a file and enter a valid transaction ID");
    if(o.value("txState").toString()=="NOT_FOUND")return "Not found by this node. No confirmation established.";
    auto parsed=parse(o.value("hex").toString());if(parsed.txid!=txid||o.value("txid").toString()!=txid)throw std::runtime_error("Transaction ID does not match transaction bytes");
    bool match=false;for(auto v:parsed.outputs)if(v.first==0&&v.second==script(digest))match=true;
    if(!match)return "MISMATCH: this transaction does not contain this file's TRU PROOF fingerprint.";
    if(o.value("txState").toString()=="CONFIRMED"&&o.value("active").toBool()&&o.value("confirmations").toDouble()>=1&&o.value("blockheight").toDouble()>=1&&digestValid(o.value("blockhash").toString()))
        return QString("CONFIRMED MATCH — connected node reports %1 confirmations at height %2. Block timestamp: %3. Recheck later; chain reorganizations can change status.").arg(o.value("confirmations").toDouble()).arg(o.value("blockheight").toDouble()).arg(o.value("blocktime").toDouble());
    return "Fingerprint matches, but NOT confirmed on the active chain. Node state: "+o.value("txState").toString();
}
class Panel final: public QWidget {
    DesktopRpc* rpc_; DesktopWalletWidget* wallet_; QLineEdit *digest_,*txid_; QLabel* status_; QPushButton *choose_,*publish_; bool busy_=false;
    void status(QString s){status_->setText(s);}
    void busy(bool b){busy_=b;choose_->setDisabled(b);publish_->setDisabled(b);txid_->setDisabled(b);}
    static QByteArray pack(QJsonObject o){return QJsonDocument(o).toJson(QJsonDocument::Compact);}
    void hashFile(){
        auto path=QFileDialog::getOpenFileName(this,"Choose original file — stays on this device");if(path.isEmpty())return;
        digest_->clear();txid_->clear();busy(true);
        struct Work { QFile f; QCryptographicHash h{QCryptographicHash::Sha256}; QFileInfo initial; Work(QString p):f(p),initial(p){} };
        auto w=std::make_shared<Work>(path);if(!w->f.open(QIODevice::ReadOnly)){busy(false);status("Cannot open file");return;}
        auto* timer=new QTimer(this);timer->setInterval(0);status("Hashing locally…");
        connect(timer,&QTimer::timeout,this,[this,w,timer]{auto bytes=w->f.read(1024*1024);if(w->f.error()!=QFile::NoError){timer->stop();timer->deleteLater();busy(false);status("File read failed");return;}w->h.addData(bytes);
            if(w->f.atEnd()){timer->stop();timer->deleteLater();busy(false);QFileInfo now(w->f.fileName());if(now.size()!=w->initial.size()||now.lastModified()!=w->initial.lastModified()){status("File changed while hashing. Select it again.");return;}digest_->setText(QString(w->h.result().toHex()));status("File fingerprint ready. No document bytes or filename leave this device.");}});timer->start();
    }
    void publish(){
        if(busy_||!digestValid(digest_->text())){status("Choose a file first.");return;}
        if(!txid_->text().isEmpty()){status("A transaction is already recorded. Verify it before starting another publication. Select a file again to explicitly start over.");return;}
        if(!wallet_->walletUnlocked()){status("Unlock Credits & Vault first.");return;}
        const auto endpoint=rpc_->endpoint();
        const auto digest=digest_->text(), from=wallet_->currentWalletAddress(), own=wallet_->walletScriptForAddress(from).toLower();busy(true);QPointer<Panel> self(this);
        wallet_->selectSafeFeeUtxo(10546,from,[self,digest,from,own,endpoint](QJsonObject u,QString error){
            if(!self)return;if(self->rpc_->endpoint()!=endpoint){self->busy(false);self->status("Connection changed. Publication cancelled.");return;}if(!error.isEmpty()){self->busy(false);self->status(error);return;}
            bool ok=false;quint64 amount=u.value("amount_atoms").toString().toULongLong(&ok);if(!ok||amount<10546){self->busy(false);self->status("Invalid exact funding amount");return;}
            quint64 change=amount-10000;QString decimal=QString::number(change/100000000)+"."+QString::number(change%100000000).rightJustified(8,'0');
            QJsonObject outputs{{from,decimal},{"data",script(digest)}};
            QJsonArray inputs{QJsonObject{{"txid",u.value("txid")},{"vout",u.value("vout")}}};
            self->rpc_->call("createrawtransaction",pack({{"inputs",inputs},{"outputs",outputs}}),[self,digest,u,own,change,endpoint](const QJsonValue& v,const QByteArray&,const QString& err){
                if(!self)return;if(self->rpc_->endpoint()!=endpoint){self->busy(false);self->status("Connection changed. Publication cancelled.");return;}QString tail,audit;QJsonObject metadata;
                QJsonObject a{{"amount_atoms",QString::number(change)},{"scriptPubKey",own}},b{{"amount_atoms","0"},{"scriptPubKey",script(digest)}};
                bool valid=err.isEmpty()&&v.isString()&& (self->wallet_->inspectPreparedIntent(v.toString(),u,QJsonArray{a,b},10000,tail,metadata,audit)||self->wallet_->inspectPreparedIntent(v.toString(),u,QJsonArray{b,a},10000,tail,metadata,audit));
                if(!valid||tail!="00"){self->busy(false);self->status("Publication rejected by local transaction audit: "+err+audit);return;}
                if(QMessageBox::question(self,"Publish TRU PROOF", "Publish this SHA-256 fingerprint permanently?\n"+digest+"\nFee: 0.00010000 TRU. Change returns to your address.\nThe fingerprint can reveal a match to a known file. It does not prove authorship or truth.",QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes){self->busy(false);return;}
                if(self->rpc_->endpoint()!=endpoint){self->busy(false);self->status("Connection changed. Publication cancelled.");return;}
                QString signedHex,id,signError;if(!self->wallet_->signPreparedTransaction(v.toString(),QJsonArray{u},signedHex,id,signError)){self->busy(false);self->status(signError);return;}
                self->txid_->setText(id);self->status("Signed; broadcasting. Keep the transaction ID and check status before retrying.");
                self->rpc_->call("sendrawtransaction",pack({{"txHex",signedHex}}),[self](const QJsonValue&,const QByteArray&,const QString& e){if(!self)return;self->busy(false);self->status(e.isEmpty()?"Broadcast submitted — not yet confirmed. Choose Verify to check.":"Broadcast outcome uncertain: "+e+". Verify the recorded transaction ID before retrying.");});
            });
        });
    }
public:
    Panel(DesktopRpc* rpc,DesktopWalletWidget* wallet,QWidget* parent=nullptr):QWidget(parent),rpc_(rpc),wallet_(wallet){
        setObjectName("truProofPanel");auto* l=new QVBoxLayout(this);auto* title=new QLabel("TRU PROOF — a fingerprint for your files");title->setObjectName("toolboxHeading");l->addWidget(title);
        auto* intro=new QLabel("Hash a document locally, publish its fingerprint, and compare the original later. Only the fingerprint is published. Keep your original bytes and receipt. A match does not prove ownership, authorship, truth, or an exact creation time. Confirmation is reported by your connected node.");intro->setWordWrap(true);l->addWidget(intro);
        choose_=new QPushButton("1 · Choose file / calculate SHA-256");l->addWidget(choose_);digest_=new QLineEdit;digest_->setReadOnly(true);digest_->setPlaceholderText("SHA-256 fingerprint");l->addWidget(digest_);
        publish_=new QPushButton("2 · Publish fingerprint — 0.00010000 TRU");l->addWidget(publish_);txid_=new QLineEdit;txid_->setPlaceholderText("Transaction ID (or paste one to verify)");l->addWidget(txid_);
        auto* check=new QPushButton("3 · Verify against connected node");l->addWidget(check);auto* save=new QPushButton("Save receipt JSON");l->addWidget(save);auto* open=new QPushButton("Open mainnet public verifier / share link and QR");l->addWidget(open);
        status_=new QLabel("Choose a file to begin. Verification needs no unlocked wallet.");status_->setTextFormat(Qt::PlainText);status_->setWordWrap(true);status_->setTextInteractionFlags(Qt::TextSelectableByMouse);l->addWidget(status_);l->addStretch();
        connect(choose_,&QPushButton::clicked,this,[this]{hashFile();});connect(publish_,&QPushButton::clicked,this,[this]{publish();});
        connect(check,&QPushButton::clicked,this,[this]{const auto id=txid_->text().trimmed().toLower(),d=digest_->text();if(busy_||!digestValid(id)||!digestValid(d)){status("Choose a file and enter a valid transaction ID first.");return;}busy(true);QPointer<Panel> self(this);rpc_->call("gettransaction",pack({{"txid",id}}),[self,id,d](const QJsonValue& v,const QByteArray&,const QString& e){if(!self)return;self->busy(false);if(!e.isEmpty()){self->status(e);return;}try{self->status(verify(v.toObject(),id,d));}catch(const std::exception& ex){self->status(QString("Verification failed: ")+ex.what());}});});
        connect(save,&QPushButton::clicked,this,[this]{auto id=txid_->text().trimmed().toLower(),d=digest_->text();if(!digestValid(id)||!digestValid(d)){status("A fingerprint and transaction ID are required.");return;}auto path=QFileDialog::getSaveFileName(this,"Save proof receipt","tru-proof.json","JSON (*.json)");if(path.isEmpty())return;QSaveFile f(path);auto bytes=QJsonDocument(QJsonObject{{"format","TRU-PROOF-1"},{"sha256",d},{"txid",id},{"rpcEndpoint",rpc_->endpoint().toString(QUrl::RemoveUserInfo|QUrl::RemoveQuery|QUrl::RemoveFragment)},{"note","Receipt is a locator, not independent confirmation. Reverify against the correct network."}}).toJson();if(!f.open(QIODevice::WriteOnly)||f.write(bytes)!=bytes.size()||!f.commit())status("Receipt could not be saved");else status("Receipt saved. Keep the original file separately.");});
        connect(open,&QPushButton::clicked,this,[this]{auto id=txid_->text().trimmed().toLower(),d=digest_->text();if(!digestValid(id)||!digestValid(d)){status("Choose a file and transaction ID first.");return;}QDesktopServices::openUrl(QUrl("https://tokenizedrealutility.com/proof/#txid="+id+"&sha256="+d));});
    }
};
}
