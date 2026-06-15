#ifndef PRE_COMPILE_H
#define PRE_COMPILE_H

#include <QObject>

class pre_compile : public QObject
{
    Q_OBJECT
public:
    explicit pre_compile(QObject *parent = 0);
    QString mainpath;
    bool lineclear;
    struct replaceMacro
    {
        QString mac;
        QString replace;
    };

    struct HalfMacro
    {
      QString halfmac;
      int no;
    };

    struct Ifnodefine
    {
      QString ifnodefine;
      int type;//标记是ifndef还是ifdef
      int no;
    };

    struct SourceNode
    {
        QString fileName;
        int line;
        QString txt;
    };

    struct TargetNode
    {
        int line;
        SourceNode sourceNode;
    };




    int targetRecLine=0;
    QList<TargetNode> targetNodes;

    QStringList targetTexts;

    replaceMacro rep;
    replaceMacro macrotemp;
    QList<replaceMacro> macrolist;//宏链表
    QList<replaceMacro> macrolisted;//排序后的宏链表

    HalfMacro hm;
    QList<HalfMacro> hmlist;

    Ifnodefine ifnd;
    QList<Ifnodefine> ifndlist;


    QList<int> endiflist;

    SourceNode toSourceNode(int targetLine);

    QString getAllFiles(QString filepath) ;//将文件中包括头文件在内的所有文件提取出来
    QString clearAllTips(QString txt);//清除所有的注释
    QString getAllIfnDefine(QString txt,int k);//获取所有的ifndef ifdef endif
    QString getAllEndif(QString txt,int k);//获取所有的endif
    QString compileLine(QString str);
    QString getAllDefine(QString txt,int k);//解析所有的宏
    QStringList precompileFile(QString filepath);//总处理函数，输入路径，直接处理完毕
    QStringList precompileFile(QStringList strlist);//总处理函数，字符串列表，直接处理完毕
    QString replaceMacro(QString txt);
private:
    SourceNode toSourceNode(QString targetStr);
signals:

public slots:
};

#endif // PRE_COMPILE_H
