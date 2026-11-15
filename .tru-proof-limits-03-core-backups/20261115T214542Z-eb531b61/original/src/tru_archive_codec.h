#pragma once
#include "tru_proof.h"
#include <QJsonParseError>
namespace tru_archive {
constexpr int Max=4*1024*1024,Chunk=61440,Part=240;
inline QString zero(){return QString(64,'0');}
inline QString hash(QByteArray b){return QString(QCryptographicHash::hash(b,QCryptographicHash::Sha256).toHex());}
inline QByteArray le(quint64 n,int bytes){QByteArray r;for(int i=0;i<bytes;i++){r+=char(n&255);n>>=8;}if(n)throw std::runtime_error("Integer overflow");return r;}
inline quint64 number(QByteArray b){if(b.size()>8)throw std::runtime_error("Invalid number");quint64 n=0;for(int i=0;i<b.size();i++)n|=quint64(static_cast<unsigned char>(b[i]))<<(8*i);return n;}
inline QByteArray vi(int n){if(n<0||n>65535)throw std::runtime_error("Count exceeds bounds");return n<253?le(n,1):QByteArray(1,char(253))+le(n,2);}
inline QString safeName(QString n){n=n.split(QRegularExpression("[/\\\\]")).last();n.replace(QRegularExpression("[\\x00-\\x1f\\x7f]"),"_");while(n.toUtf8().size()>120)n.chop(1);return n.isEmpty()||n=="."||n==".."?"recovered-file.bin":n;}
inline QString safeUrl(QString s){QUrl u(s);QString h=u.host().toLower();if(!u.isValid()||u.scheme()!="https"||h.isEmpty()||!u.userInfo().isEmpty()||u.hasFragment()||s.size()>1000||h.contains(':')||QRegularExpression("^(localhost|127\\.|10\\.|192\\.168\\.|169\\.254\\.|0\\.|172\\.(1[6-9]|2[0-9]|3[01])\\.)").match(h).hasMatch())throw std::runtime_error("Use a public HTTPS URL without credentials or fragment");return u.toString(QUrl::FullyEncoded);}
inline QString push(QByteArray b){if(b.isEmpty()||b.size()>254)throw std::runtime_error("Relay payload limit exceeded");return QString((QByteArray(1,char(0x6a))+(b.size()<=75?le(b.size(),1):QByteArray(1,char(0x4c))+le(b.size(),1))+b).toHex());}
inline QByteArray unpush(QString s){auto b=QByteArray::fromHex(s.toLatin1());if(b.size()<3||uchar(b[0])!=0x6a)throw std::runtime_error("Missing data marker");int n=uchar(b[1]);if(n>0&&n<=75&&b.size()==n+2)return b.mid(2);if(n==0x4c&&uchar(b[2])>75&&uchar(b[2])<=254&&b.size()==uchar(b[2])+3)return b.mid(3);throw std::runtime_error("Noncanonical data push");}
inline QStringList envelope(int kind,QString digest,int index,int count,int size,QString prev,QByteArray payload){
 if(kind<0||kind>2||!tru_proof::digestValid(digest)||!tru_proof::digestValid(prev)||index<0||index>69||count<0||count>69||size<0||size>Max||payload.size()>Chunk)throw std::runtime_error("Invalid archive envelope");
 QByteArray h="TRUA2";h+=char(kind);h+=QByteArray::fromHex(digest.toLatin1());h+=le(index,4)+le(count,4)+le(size,4);h+=QByteArray::fromHex(prev.toLatin1());h+=QByteArray::fromHex(hash(payload).toLatin1());h+=le(payload.size(),4);QStringList scripts{push(h)};
 for(int off=0,i=0;off<payload.size();off+=Part,++i)scripts.append(push(QByteArray("TRUD2")+le(i,2)+payload.mid(off,Part)));return scripts;
}
inline QString build(QJsonObject u,QStringList scripts,quint64 fee){
 bool ok=false;auto amount=u.value("amount_atoms").toString().toULongLong(&ok);auto id=u.value("txid").toString(),spk=u.value("scriptPubKey").toString();double v=u.value("vout").toDouble(-1);
 if(!ok||amount>2100000000000000ULL||fee>amount||amount-fee<546||!tru_proof::digestValid(id)||v<0||v>4294967295.0||v!=quint32(v)||!QRegularExpression("^76a914[0-9a-f]{40}88ac$").match(spk).hasMatch()||scripts.isEmpty()||scripts.size()>257)throw std::runtime_error("Invalid safe funding input");
 QByteArray raw=le(1,4)+vi(1)+QByteArray::fromHex(id.toLatin1())+le(quint32(v),4)+vi(0)+le(0xffffffff,4)+vi(scripts.size()+1)+le(amount-fee,8)+vi(25)+QByteArray::fromHex(spk.toLatin1());
 for(auto s:scripts){unpush(s);if(s.size()/2-1>256)throw std::runtime_error("Relay payload exceeds 256 bytes");auto b=QByteArray::fromHex(s.toLatin1());raw+=le(0,8)+vi(b.size())+b;}raw+=le(0,4)+char(0);return QString(raw.toHex());
}
inline quint64 fee(QStringList scripts){QJsonObject u{{"txid",QString(64,'1')},{"vout",0},{"scriptPubKey","76a914"+QString(40,'2')+"88ac"},{"amount_atoms","2100000000000000"}};return qMax<quint64>(10000,build(u,scripts,0).size()/2+110);}
struct Envelope {int kind,index,count,size;QString digest,prev;QByteArray payload;};
inline Envelope decode(QJsonObject o,QString id,bool confirmed=true){
 auto rawBytes=QByteArray::fromHex(o.value("hex").toString().toLatin1());
 if(rawBytes.size()<47||rawBytes.left(5)!=QByteArray::fromHex("0100000001")||uchar(rawBytes[41])>=253||rawBytes.mid(42+uchar(rawBytes[41]),4)!=QByteArray::fromHex("ffffffff")||rawBytes.right(5)!=QByteArray(5,0))throw std::runtime_error("Unsupported archive input/version/locktime shape");
 auto p=tru_proof::parse(o.value("hex").toString());if(!tru_proof::digestValid(id)||p.txid!=id||o.value("txid").toString()!=id)throw std::runtime_error("Transaction bytes/ID mismatch");
 if(confirmed&&!(o.value("txState").toString()=="CONFIRMED"&&o.value("active").toBool()&&o.value("confirmations").toDouble()>=1&&o.value("blockheight").toDouble()>=1&&tru_proof::digestValid(o.value("blockhash").toString())))throw std::runtime_error("Transaction is not confirmed on active chain");
 if(p.outputs.size()<2||p.outputs.size()>258||p.outputs[0].first<546||!QRegularExpression("^76a914[0-9a-f]{40}88ac$").match(p.outputs[0].second).hasMatch())throw std::runtime_error("Unsupported archive output shape");
 QVector<QByteArray> data;for(int i=1;i<p.outputs.size();++i){if(p.outputs[i].first)throw std::runtime_error("Nonzero archive output");data.append(unpush(p.outputs[i].second));}auto h=data[0];if(h.size()!=118||h.left(5)!="TRUA2")throw std::runtime_error("Not a TRU ARCHIVE v2 transaction");
 Envelope a{uchar(h[5]),int(number(h.mid(38,4))),int(number(h.mid(42,4))),int(number(h.mid(46,4))),QString(h.mid(6,32).toHex()),QString(h.mid(50,32).toHex()),{}};auto len=number(h.mid(114,4));
 if(a.kind>2||a.index<0||a.index>69||a.count<0||a.count>69||a.size<0||a.size>Max||len>Chunk||data.size()-1!=int((len+Part-1)/Part))throw std::runtime_error("Invalid archive bounds");
 for(int i=1;i<data.size();i++){auto b=data[i];if(b.left(5)!="TRUD2"||number(b.mid(5,2))!=quint64(i-1)||b.size()!=7+qMin<int>(Part,int(len)-(i-1)*Part))throw std::runtime_error("Missing or reordered fragments");a.payload+=b.mid(7);}
 if(a.payload.size()!=int(len)||hash(a.payload)!=QString(h.mid(82,32).toHex()))throw std::runtime_error("Chunk checksum mismatch");return a;
}
struct Plan {QByteArray data;QString digest;QJsonObject descriptor;int count;quint64 totalFee=0;};
inline QStringList step(const Plan& p,int i,QString prev){if(i<p.count)return envelope(0,p.digest,i,p.count,p.data.size(),prev,p.data.mid(i*Chunk,Chunk));if(i!=p.count)throw std::runtime_error("Upload completed");auto d=p.descriptor;d["lastChunk"]=prev;return envelope(d.value("mode").toString()=="reference"?2:1,p.digest,i,p.count,p.data.size(),prev,QJsonDocument(d).toJson(QJsonDocument::Compact));}
inline Plan plan(QByteArray bytes,QString filename,QString reference={}){if(bytes.size()>Max)throw std::runtime_error("Initial archive limit is 4 MiB");Plan p;p.data=bytes;p.digest=hash(bytes);p.count=reference.isEmpty()?(bytes.size()+Chunk-1)/Chunk:0;p.descriptor={{"format","TRU-ARCHIVE-2"},{"mode",reference.isEmpty()?"chain":"reference"},{"name",safeName(filename)},{"size",bytes.size()},{"sha256",p.digest},{"chunkBytes",Chunk},{"chunks",p.count}};if(!reference.isEmpty())p.descriptor["url"]=safeUrl(reference);for(int i=0;i<=p.count;i++)p.totalFee+=fee(step(p,i,zero()));return p;}
inline QJsonObject manifest(QJsonObject o,QString id){auto a=decode(o,id);if(a.kind!=1&&a.kind!=2)throw std::runtime_error("Enter the final manifest transaction ID");if(QString::fromUtf8(a.payload).toUtf8()!=a.payload)throw std::runtime_error("Invalid UTF-8 manifest");QJsonParseError e;auto doc=QJsonDocument::fromJson(a.payload,&e);if(e.error!=QJsonParseError::NoError||!doc.isObject())throw std::runtime_error("Malformed manifest JSON");auto m=doc.object();auto n=m.value("name").toString();if(m.value("format").toString()!="TRU-ARCHIVE-2"||m.value("sha256").toString()!=a.digest||m.value("size").toDouble(-1)!=a.size||m.value("chunks").toDouble(-1)!=a.count||a.index!=a.count||m.value("chunkBytes").toInt()!=Chunk||m.value("lastChunk").toString()!=a.prev||n.isEmpty()||safeName(n)!=n)throw std::runtime_error("Manifest fields disagree with commitment");if(a.kind==1&&(m.value("mode").toString()!="chain"||a.count!=(a.size+Chunk-1)/Chunk))throw std::runtime_error("Invalid chain manifest");if(a.kind==2&&(m.value("mode").toString()!="reference"||a.count||a.prev!=zero()||safeUrl(m.value("url").toString())!=m.value("url").toString()))throw std::runtime_error("Invalid reference manifest");if(!a.count&&a.prev!=zero())throw std::runtime_error("Invalid first link");return m;}
}
