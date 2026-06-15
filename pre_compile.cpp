#include "pre_compile.h"
#include <QFileDialog>
#include <QFile>
#include<QTextStream>
#include<QDebug>
pre_compile::pre_compile(QObject *parent) : QObject(parent)
{
    lineclear=false;
}

QString pre_compile::getAllFiles(QString filepath)
{
    QString outtxt;//必須定義成局部變量
    QFileInfo fileinfo(filepath);
    mainpath=fileinfo.path();//截取文件中的文件夹路径

    int r=0;
    SourceNode source;
    source.fileName=filepath;
    TargetNode target;
    QFile f(filepath);
    if(f.open(QFile::ReadOnly))
    {
        QTextStream txtout(&f);
        QString temp;
        /////第一次循环，搜索所有的include
        while (!txtout.atEnd())
        {
            temp=txtout.readLine();
            temp=temp.trimmed();

            target.line=targetRecLine;
            target.sourceNode.fileName=filepath;
            target.sourceNode.line=r;
            target.sourceNode.txt=temp;
            targetNodes.append(target);

            targetRecLine ++;
            r++;

            if(temp.mid(0,1)=="#")//解析define ,#与define之间可以有空格,将所有的宏定义添加到链表中
            {
                int m=temp.indexOf("include",1);
                if(m==-1)
                {
                    m=temp.indexOf("INCLUDE",1);
                }
                if(m!=-1)//说明包含include字符,解析后要将此行去除
                {
                    int m0=temp.indexOf("\"",1);//第一个双引号的位置,从第0个字符开始查找,对于<>包含的文件不予处理
                    int m1=temp.indexOf("\"",m0+1);//第二个双引号的位置，从第1个字符开始查找
                    if(m0!=-1&&m1!=-1)//说明存在两个引号
                    {
                        QString filename=temp.mid(m0+1,m1-m0-1);//获取文件名
                         //  qDebug()<<filename<<m0<<m1;
                        outtxt+=getAllFiles(mainpath+"/"+filename);//递归调用


                        temp.clear();
                    }
                }
            }
            outtxt+=temp+"\r\n";
        }
    }
    return outtxt;
}

QString pre_compile::clearAllTips(QString txt)//清除所有的注释
{
    ////////////////////////去除字符串两端的空白字符,必须返回给原字符串
    txt=txt.trimmed();
    ////////////////////////去掉文件中的注释行
    if(txt.mid(0,2)=="/*")
    {
        lineclear=true;
    }
    if(txt.indexOf("\"")==-1&&txt.indexOf("*/")!=-1)//如果某一行没有引号并且有*/，
    {
        txt.clear();
        lineclear=false;
    }
    if(txt.mid(0,2)=="//"||txt.mid(0,1)==";"||txt==""||lineclear==true)//去掉注释行
    {
        txt.clear();
    }
    if(txt.indexOf("//",2)!=-1)//去掉语句尾部的注释语句
    {
        txt=txt.left(txt.indexOf("//",2));
        txt=txt.trimmed();
    }
    if(txt.indexOf(";",2)!=-1)//去掉语句尾部的注释语句
    {
        txt=txt.left(txt.indexOf(";",2));
        txt=txt.trimmed();
    }
    return txt;
}

QString pre_compile::compileLine(QString str)//解析@on @off @set_on @set_off @define_dpr_m @define_m
{

    if(str.indexOf("@ON")!=-1)//如果包含@ON
    {
        int mm=str.indexOf("@ON");
        int m0=str.indexOf("(",mm);
        int m1=str.indexOf(")",m0);
        QString para=str.mid(m0+1,m1-m0-1);//提取括号内的字符串
        int m2=para.indexOf(",");
        QString para1=para.mid(0,m2);
        para1=para1.trimmed();//去除参数1的首尾空白符
        QString para2=para.right(para.length()-m2-1);
        para2=para2.trimmed();//去除参数2的首尾空白符

        str=str.left(mm)+para1+"&"+para2+"="+para2+str.right(str.length()-m1-1);
    }
    else if(str.indexOf("@OFF")!=-1)//如果包含@OFF
    {
        int mm=str.indexOf("@OFF");
        int m0=str.indexOf("(",mm);
        int m1=str.indexOf(")",m0);
        QString para=str.mid(m0+1,m1-m0-1);//提取括号内的字符串
        int m2=para.indexOf(",");
        QString para1=para.mid(0,m2);
        para1=para1.trimmed();//去除参数1的首尾空白符
        QString para2=para.right(para.length()-m2-1);
        para2=para2.trimmed();//去除参数2的首尾空白符

        str=str.left(mm)+para1+"&"+para2+"!="+para2+str.right(str.length()-m1-1);
    }
    else if(str.indexOf("@SET_ON")!=-1)//如果包含@SET_ON
    {
        int mm=str.indexOf("@SET_ON");
        int m0=str.indexOf("(",mm);
        int m1=str.indexOf(")",m0);
        QString para=str.mid(m0+1,m1-m0-1);//提取括号内的字符串
        int m2=para.indexOf(",");
        QString para1=para.mid(0,m2);
        para1=para1.trimmed();//去除参数1的首尾空白符
        QString para2=para.right(para.length()-m2-1);
        para2=para2.trimmed();//去除参数2的首尾空白符

        str=str.left(mm)+para1+"="+para1+"|"+para2+str.right(str.length()-m1-1);
    }
    else if(str.indexOf("@SET_OFF")!=-1)//如果包含@SET_OFF
    {
        int mm=str.indexOf("@SET_OFF");
        int m0=str.indexOf("(",mm);
        int m1=str.indexOf(")",m0);
        QString para=str.mid(m0+1,m1-m0-1);//提取括号内的字符串
        int m2=para.indexOf(",");
        QString para1=para.mid(0,m2);
        para1=para1.trimmed();//去除参数1的首尾空白符
        QString para2=para.right(para.length()-m2-1);
        para2=para2.trimmed();//去除参数2的首尾空白符

        str=str.left(mm)+para1+"="+para1+"&("+para1+"^"+para2+")"+str.right(str.length()-m1-1);
    }
    else if(str.indexOf("@DEFINE_DPR_M")!=-1)
    {
        int m0=str.indexOf("(");
        int m1=str.indexOf(")");
        if(m0!=-1&&m1!=-1)
        {
            QString tmp=str.mid(m0+1,m1-m0-1);
            QStringList listtmp=tmp.split(",");
            QString tmp0=tmp.right(tmp.length()-tmp.indexOf("$"));
            tmp0=tmp0.insert(1,"60");
            if(listtmp.count()>=3)
            {
            str=listtmp[0]+"->"+listtmp[1]+":"+tmp0;
            }
        }
    }
    else if(str.indexOf("@DEFINE_M")!=-1)
    {
        int m0=str.indexOf("(");
        int m1=str.indexOf(")");
        if(m0!=-1&&m1!=-1)
        {
            QString tmp=str.mid(m0+1,m1-m0-1);
            QStringList listtmp=tmp.split(",");
            QString tmp0=tmp.right(tmp.length()-tmp.indexOf("$"));
            tmp0=tmp0.replace("00","");
            if(listtmp.count()>=3)
            {
            str=listtmp[0]+"->"+listtmp[1]+":"+tmp0;
            }
        }
    }
    return str;
}

QString pre_compile::getAllDefine(QString txt,int k)//解析所有的宏
{

    txt=txt.trimmed();
    if(txt.mid(0,1)=="#")
    {

        int k0=txt.indexOf("define");
        if(k0==-1)
        {
           k0=txt.indexOf("DEFINE");
        }
        if(k0!=-1)//说明包含define字符,解析后要将此行去除
        {
            int m0=txt.indexOf("//");
            int m1=txt.indexOf(";",1);
            if(m0!=-1)//说明此语句后仍然包含注释语句
            {
                txt=txt.left(m0);
            }
            if(m1!=-1)
            {
               txt=txt.left(m1);
            }
            QString str1,str2;
            QString str=txt.mid(k0+6,txt.length()-k0-6);
            str=str.trimmed();//去除首尾空格
           if(str.indexOf(" ")!=-1)
           {
            str1=str.mid(0,str.indexOf(" "));//获取空格之前的字符
            str1=str1.trimmed();
            rep.mac=str1;

            str2=str.mid(str.indexOf(" "),str.length()-str.indexOf(" "));
            str2=str2.trimmed();
            rep.replace=str2;

           }
           else if(str.indexOf("\t")!=-1)
           {
               str1=str.mid(0,str.indexOf("\t"));//获取空格之前的字符
               str1=str1.trimmed();
               rep.mac=str1;

               str2=str.mid(str.indexOf("\t"),str.length()-str.indexOf("\t"));
               str2=str2.trimmed();
               rep.replace=str2;

           }
           else if(str.indexOf(" ")==-1)//说明是个半宏
           {
               hm.halfmac=str;
               hm.no=k;//这个半宏的下标要与ifndef的下标进行比较
               hmlist.append(hm);

           }
            macrolist.append(rep);
            txt.clear();
        }
    }
    return txt;

}

QString pre_compile::getAllIfnDefine(QString txt,int k)//获取所有的ifndef ifdef endif
{
    txt=txt.trimmed();
    if(txt.mid(0,1)=="#")
    {

        int k0=txt.indexOf("ifndef");
        if(k0==-1)
        {
            k0=txt.indexOf("IFNDEF");
        }
        if(k0!=-1)//说明包含ifndef字符,解析后要将此行去除
        {
            int m0=txt.indexOf("//");
            int m1=txt.indexOf(";",1);
            if(m0!=-1)//说明此语句后仍然包含注释语句
            {
                txt=txt.left(m0);
            }
            if(m1!=-1)
            {
               txt=txt.left(m1);
            }
            QString str=txt.mid(k0+6,txt.length()-k0-6);
            str=str.trimmed();//去除首尾空格
            ifnd.ifnodefine=str;
            ifnd.type=0;//表明这是ifndef
            ifnd.no=k;
            ifndlist.append(ifnd);

            txt.clear();
        }
        int k1=txt.indexOf("ifdef");
        if(k1==-1)
        {
            k1=txt.indexOf("IFDEF");
        }
        if(k1!=-1)//说明包含ifdef字符,解析后要将此行去除
        {
            int m0=txt.indexOf("//");
            int m1=txt.indexOf(";",1);
            if(m0!=-1)//说明此语句后仍然包含注释语句
            {
                txt=txt.left(m0);
            }
            if(m1!=-1)
            {
               txt=txt.left(m1);
            }
            QString str=txt.mid(k1+5,txt.length()-k1-5);
            str=str.trimmed();//去除首尾空格
            ifnd.ifnodefine=str;
            ifnd.type=1;//表明这是ifdef
            ifnd.no=k;//这个值是传递进来的值
            ifndlist.append(ifnd);

            txt.clear();
        }
        int k2=txt.indexOf("endif");
        if(k2==-1)
        {
            k2=txt.indexOf("ENDIF");
        }
        if(k2!=-1)//说明包含ifdef字符,解析后要将此行去除
        {
            ifnd.ifnodefine="endif";
            ifnd.type=2;//表明这是ifdef
            ifnd.no=k;//这个值是传递进来的值
            ifndlist.append(ifnd);
            txt.clear();
        }

    }

    return txt;
}

QString pre_compile::getAllEndif(QString txt,int k)
{
    txt=txt.trimmed();
    if(txt.mid(0,1)=="#")
    {
        int k=txt.indexOf("endif");
        if(k==-1)
        {
            k=txt.indexOf("ENDIF");
        }
        if(k!=-1)//说明包含endif字符,解析后要将此行去除
        {
            endiflist.append(k);
            txt.clear();
        }
    }
    return txt;
}

QString pre_compile::replaceMacro(QString txt)
{
    for(int i=0;i<macrolisted.count();i++)
    {
        int index=txt.indexOf(macrolisted[i].mac);
        if(index!=-1)
        {
            txt=txt.replace(macrolisted[i].mac,macrolisted[i].replace);                   // qDebug()<<temp;
            // break;//防止出現CLNT_WAIT_COUNT_P = CLNT_WAIT_COUNT_P + 1的情況
        }
        //即使不等于-1也不要退出循环，因为可能有2个以上的宏需要替换,甚至有一个宏需要替换几次，如：VS_PARTS_COUNT_M = VS_PARTS_COUNT_M + 1
    }
    return txt;
}

QStringList pre_compile::precompileFile(QString filepath)
{
    //第一步，打开文件，获取所有的字符串
    QString textout;
    textout=getAllFiles(filepath);
    qDebug()<< "debug1" <<textout.size();
    QStringList strlist=textout.split(QRegExp("\r\n"));//按照换行符将文件拆分成字符串链表
    qDebug() << "debug2" << strlist.size();
    //第二步，清空链表中的所有注释语句list
    macrolist.clear();
    macrolisted.clear();
    hmlist.clear();
    ifndlist.clear();

    targetRecLine=0;
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,clearAllTips(strlist[i]));
        strlist.replace(i,compileLine(strlist[i]));
        strlist.replace(i,getAllDefine(strlist[i],i));
        strlist.replace(i,getAllIfnDefine(strlist[i],i));
        strlist.replace(i,getAllEndif(strlist[i],i));
    }
    //第三步，执行@on @off @seton @setoff替换
   // for(int i=0;i<strlist.count();i++)
    {

    }
    //第四步，提取全部的宏和半宏
    //解析全部的宏和半宏定义,提取宏，并将宏清空
  //  for(int i=0;i<strlist.count();i++)
    {

    }
    //第五步获取全部的ifdef ifndef endif等定义
  //  for(int i=0;i<strlist.count();i++)
    {

    }
 //   for(int i=0;i<strlist.count();i++)
    {

    }
    //第6步，所有的半宏条件编译
    ///所有的半宏条件编译,1嵌套模式,顺序模式，混合模式，if-if-if  endif-endif-endif;if-endif-if-endif

    for(int k=ifndlist.count()-1;k>=0;k--)//逆序查找所有的ifdef ifndef语句
    {
        bool defined=false;
        int no=-1;
        for(int m=0;m<hmlist.count();m++)
        {
            if(hmlist[m].halfmac==ifndlist[k].ifnodefine)//如果半宏已经被定义
                defined=true;
            no=hmlist[m].no;
            break;
        }
        if(ifndlist[k].type==0)//如果是ifndef
        {
            if(defined==false)//如果半宏未被定义，不做处理
            {
            }
            else if(defined==true)//如果已被定义
            {
                if(no>=ifndlist[k].no)//如果半宏在ifndef之后被定义,不做处理
                {
                }
                else if(no>0&&no<ifndlist[k].no)//如果半宏在ifndef之前定义,则将strlist中间的语句全部替换为空
                {
                    /////寻找配对的endif
                    int sum=0;
                    for(int f=k;f<ifndlist.count()-1;f++)
                    {
                        if(ifndlist[f].ifnodefine!="endif")
                        {
                            sum+=1;
                        }
                        else
                        {
                            sum-=1;
                        }
                        if(sum==0)
                        {
                            for(int t=ifndlist[k].no;t<ifndlist[f].no;t++)
                            {
                                strlist.replace(t,"");
                            }
                            break;
                        }
                    }
                    for(int f=ifndlist[k].no;f<endiflist[endiflist.count()-k-1];f++)
                    {
                        strlist.replace(f,"");
                    }
                }
            }
        }
        else if(ifndlist[k].type==1)//如果定义的是ifdef
        {
            if(defined==true)//如果半宏被定义，不做处理
            {
            }
            else if(defined==false)//如果未被定义
            {
                int sum=0;
                for(int f=k;f<ifndlist.count()-1;f++)
                {
                    if(ifndlist[f].ifnodefine!="endif")
                    {
                        sum+=1;
                    }
                    else
                    {
                        sum-=1;
                    }
                    if(sum==0)
                    {
                        for(int t=ifndlist[k].no;t<ifndlist[f].no;t++)
                        {
                            strlist.replace(t,"");
                        }
                        break;
                    }
                }
            }
        }
    }
    //第七步，替换全部的宏
    //先对宏按照长度由长到短排序
    macrotemp.mac="";
    macrotemp.replace="";

    macrolisted.insert(0,macrotemp);



    for(int i=0;i<macrolist.count();i++)
    {
        for(int k=0;k<=i;k++)
        {
            //////因为macrolisted的最后一个为空，因此，宏链表中的任一个宏总会比最后一个的长度长

            if(macrolist[i].mac.length()>=macrolisted[k].mac.length())
            {
                macrolisted.insert(k,macrolist[i]);
                break;
            }
            else
            {
                if(k==i)
                {
                    macrolisted.append(macrolist[i]);
                }
            }

        }
    }
    macrolisted.removeLast();
    //去除空行
    for(int i=0;i<strlist.count();)
    {
        if(strlist[i]=="")
        {
            strlist.removeAt(i);
            for(int j=0;j<targetNodes.size();j++)
            {
                if(targetNodes[j].line>i)
                {
                    targetNodes[j].line--;
                }
            }
            for(int j=0;j<targetNodes.size();j++)
            {
                if(targetNodes[j].line==i)
                {
                    targetNodes.removeAt(j);
                }
            }
        }
        else
        {
            i++;
        }
    }
    //排序完成后，执行宏替换

    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,replaceMacro(strlist[i]));
    }
    qDebug()<<strlist.count()<<"jj";
    targetTexts=strlist;
    return strlist;
}

QStringList pre_compile::precompileFile(QStringList strlist)
{
    targetRecLine=0;
    //第二步，清空链表中的所有注释语句
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,clearAllTips(strlist[i]));
    }
    //第三步，执行@on @off @seton @setoff替换
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,compileLine(strlist[i]));
    }
    //第四步，提取全部的宏和半宏
    //解析全部的宏和半宏定义,提取宏，并将宏清空
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,getAllDefine(strlist[i],i));
    }
    //第五步获取全部的ifdef ifndef endif等定义
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,getAllIfnDefine(strlist[i],i));
    }
    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,getAllEndif(strlist[i],i));
    }
    //第6步，所有的半宏条件编译
    ///所有的半宏条件编译,1嵌套模式,顺序模式，混合模式，if-if-if  endif-endif-endif;if-endif-if-endif

    for(int k=ifndlist.count()-1;k>=0;k--)//逆序查找所有的ifdef ifndef语句
    {
        bool defined=false;
        int no=-1;
        for(int m=0;m<hmlist.count();m++)
        {
            if(hmlist[m].halfmac==ifndlist[k].ifnodefine)//如果半宏已经被定义
                defined=true;
            no=hmlist[m].no;
            break;
        }
        if(ifndlist[k].type==0)//如果是ifndef
        {
            if(defined==false)//如果半宏未被定义，不做处理
            {
            }
            else if(defined==true)//如果已被定义
            {
                if(no>=ifndlist[k].no)//如果半宏在ifndef之后被定义,不做处理
                {
                }
                else if(no>0&&no<ifndlist[k].no)//如果半宏在ifndef之前定义,则将strlist中间的语句全部替换为空
                {
                    /////寻找配对的endif
                    int sum=0;
                    for(int f=k;f<ifndlist.count()-1;f++)
                    {
                        if(ifndlist[f].ifnodefine!="endif")
                        {
                            sum+=1;
                        }
                        else
                        {
                            sum-=1;
                        }
                        if(sum==0)
                        {
                            for(int t=ifndlist[k].no;t<ifndlist[f].no;t++)
                            {
                                strlist.replace(t,"");
                            }
                            break;
                        }
                    }
                    for(int f=ifndlist[k].no;f<endiflist[endiflist.count()-k-1];f++)
                    {
                        strlist.replace(f,"");
                    }
                }
            }
        }
        else if(ifndlist[k].type==1)//如果定义的是ifdef
        {
            if(defined==true)//如果半宏被定义，不做处理
            {
            }
            else if(defined==false)//如果未被定义
            {
                int sum=0;
                for(int f=k;f<ifndlist.count()-1;f++)
                {
                    if(ifndlist[f].ifnodefine!="endif")
                    {
                        sum+=1;
                    }
                    else
                    {
                        sum-=1;
                    }
                    if(sum==0)
                    {
                        for(int t=ifndlist[k].no;t<ifndlist[f].no;t++)
                        {
                            strlist.replace(t,"");
                        }
                        break;
                    }
                }
            }
        }
    }
    //第七步，替换全部的宏
    //先对宏按照长度由长到短排序
    macrotemp.mac="";
    macrotemp.replace="";

    macrolisted.insert(0,macrotemp);



    for(int i=0;i<macrolist.count();i++)
    {
        for(int k=0;k<=i;k++)
        {
            //////因为macrolisted的最后一个为空，因此，宏链表中的任一个宏总会比最后一个的长度长

            if(macrolist[i].mac.length()>=macrolisted[k].mac.length())
            {
                macrolisted.insert(k,macrolist[i]);
                break;
            }
            else
            {
                if(k==i)
                {
                    macrolisted.append(macrolist[i]);
                }
            }

        }
    }
    macrolisted.removeLast();
    //去除空行
    for(int i=0;i<strlist.count();)
    {
        if(strlist[i]=="")
        {
            strlist.removeAt(i);
        }
        else
        {
            i++;
        }
    }
      //排序完成后，执行宏替换

    for(int i=0;i<strlist.count();i++)
    {
        strlist.replace(i,replaceMacro(strlist[i]));
    }
    targetTexts=strlist;
    return strlist;
}

pre_compile::SourceNode
pre_compile::toSourceNode(int targetLine)
{
    SourceNode s;
    for(int i=0;i<targetNodes.size();i++)
    {
        if(targetNodes[i].line==targetLine)
        {
            s=targetNodes[i].sourceNode;
        }
    }
    return s;
}

pre_compile::SourceNode
pre_compile::toSourceNode(QString targetStr)
{
    SourceNode s;

    for(int i=0;i<targetTexts.size();i++)
    {
        if(targetTexts[i]==targetStr)
        {
            qDebug() << "debug3" << targetTexts[i] << targetStr;
            s=toSourceNode(i);
            break;
        }
    }
    return s;
}
