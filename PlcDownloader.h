#ifndef PLCDOWNLOADER_H
#define PLCDOWNLOADER_H
/*
PlcDownloader 用于plc下载
plc文本需要分割成多个数据块下载 所以将此功能单独成类
使用方法
(1) init() 初始化
(2) advance() 提取要发送的文本
(3) 将要发送的文本 按协议添加帧头
(4) 发送
(5) 收到回复 调用responsed()
(6) 判断linecount()>sureline() 是 返回(2). 否 plc文本发送完成
*/
#include <QString>
#include <QStringList>
#include <QMap>
#include "pre_compile.h"
#include <QDebug>
class PlcDownloader {
public:
    PlcDownloader() : _sureline(0),_onceline(0),maxonce(650){}
    //用文本直接初始化 分行符用\r或\n都可以
    int init(QString text)
    {
        int res=0;
        _sureline=0;
        _onceline=0;
        res=simplify(text);
        this->text=text;
        texts=text.split("\r");
        return res;
    }
    //用文本list初始化 lines是已分行的文本
    int init(QStringList lines)
    {
        QString s;
        for(int i=0;i<lines.size();++i) {
            s.append(lines[i].trimmed());
            if(i<lines.size()-1) {s.append("\r");}
        }
        init(s);
        return 0;
    }
    //如果发送的一包数据已回复 调用这个函数
    void responsed()
    {
        _sureline+=_onceline;
        _onceline=0;
    }
    //提取要发送的数据 lineMap是下位机返回的行号与文本对应的行号的表
    //例如返回错误行号2 那么对应文本的行是lineMap[2] 注意 函数会将每行文本末尾添加<分号>和<行号>
    QByteArray advance(QMap<int,int> &lineMap)
    {
        int index=0;
        QByteArray ba;
        for(int i=_sureline;i<texts.size();++i) {
            ba=packet(texts,_sureline,i,lineMap);
            index=i;
            if(ba.size()>maxonce) {
                index=i-1;
                break;
            }
        }
        ba=packet(texts, _sureline, index, lineMap);
        _onceline=index-_sureline+1;
        return ba;
    }
    //处理文本的换行符
    static int simplify(QString &text)
    {
        QStringList ss;
        QString s;
        QRegExp re;
        int index=0;
        text.replace("\r\n","\r");
        text.replace("\n\r","\r");
        text.replace("\n","\r");
        ss=text.split("\r");
        text.clear();
        for(int i=0;i<ss.size();++i) {
            s=ss[i];
            re.setPattern("//");
            index=re.indexIn(s);
            if(index>=0) {
                s.chop(s.size()-index);
            }
            re.setPattern(";");
            index=re.indexIn(s);
            if(index>=0) {
                s.chop(s.size()-index);
            }
            s=s.trimmed();
            text.append(s);
            if(i<ss.size()-1) text.append("\r");
        }
        return 0;
    }
    //去除文本的注释
    static int uncomment(QStringList &texts) {
        QRegExp re1(";"),re2("//"),re3("/\\*"),re4("\\*/");
        int pos=0;
        QString s;
        int leftline=0,rightline=0;
        int leftpos=0,rightpos=0;
        bool hasleft=false,hasright=false;
        int index=0;
        for(int i=0;i<texts.size();++i) {
            pos=re1.indexIn(texts[i]);
            if(pos>=0) {
                texts[i].remove(pos,texts[i].size()-pos);
                continue;
            }
            pos=re2.indexIn(texts[i]);
            if(pos>=0) {
                texts[i].remove(pos,texts[i].size()-pos);
                continue;
            }
        }
        while(index<texts.size()) {
            if(!hasleft && !hasright) {
                leftpos=re3.indexIn(texts[index]);
                if(leftpos>=0) {
                    hasleft=true;
                    leftline=index;
                }
                if(hasleft) {
                    rightpos=re4.indexIn(texts[index],leftpos+re3.matchedLength());
                    if(rightpos>=0) {
                        hasright=true;
                        rightline=index;
                    }
                }
            }
            if(hasleft && !hasright) {
                rightpos=re4.indexIn(texts[index]);
                if(rightpos>=0) {
                    hasright=true;
                    rightline=index;
                }
            }
            if(hasleft && hasright) {
                if(leftline==rightline) {
                    texts[index].remove(leftpos,rightpos+re4.matchedLength()-leftpos);
                    hasleft=false;
                    hasright=false;
                }
                else {
                    texts[leftline].remove(leftpos,rightpos+re4.matchedLength()-leftpos);
                    for(int i=leftline+1;i<rightline;++i) {
                        texts[i].clear();
                    }
                    texts[rightline].remove(0,rightpos+re4.matchedLength());
                    hasleft=false;
                    hasright=false;
                }
            }
            if(!hasleft && hasright) {
                return -1;
            }
            ++index;
        }
        return 0;
    }
    //文本的startline行 到lastline行的文本打包成数据
    static QByteArray packet(QStringList texts,int startline,int lastline,QMap<int,int> &lineMap)
    {
        QByteArray ba;
        QString s;
        int line=0;
        if(startline<=0) {
            ba.append(";");
            ba.append(char(0x00));
            ba.append(";");
            ba.append(char(0x00));
            ba.append(";");
            ba.append(char(0x00));
            line=line+3;
        }
        startline=startline<0?0:startline;
        lastline = lastline<texts.size()?lastline:(texts.size()-1);
        lineMap.clear();
        for(int i=startline;i<=lastline;++i) {
            s=texts[i].trimmed();
            if(s.size()>0) {
                ba.append(s);
                ba.append(";");
                ba.append(QString::number(line+1));
                ba.append(char(0x00));
                lineMap[line]=i;
                ++line;
            }
        }
        if(texts.size()-1<=lastline) {
            ba.append("CLOSE");
            ba.append(char(0x00));
        }
        return ba;
    }
    //文本的总行数
    int linecount()
    {
        return texts.size();
    }
    //确认发送的行数
    int sureline()
    {
        return _sureline;
    }
    //本次发送 但未回复的行数
    int onceline()
    {
        return _onceline;
    }
public:
    QString text;
    QStringList texts;
    int _sureline;
    int _onceline;
public:
    //每次最多发送的数据长度
    const int maxonce;
};

#endif // PLCDOWNLOADER_H
