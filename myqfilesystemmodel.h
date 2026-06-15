#ifndef MYQFILESYSTEMMODEL_H
#define MYQFILESYSTEMMODEL_H

#include <QFileSystemModel>
#include <QCache>
#include <QDebug>
#include <QSet>
#include <QPersistentModelIndex>



class MyQFileSystemModel :  public QFileSystemModel
{
public:
    MyQFileSystemModel();
//    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
//    qint64 size(const QModelIndex &index)const;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void FlushData();


    Qt::ItemFlags flags(const QModelIndex &index) const;

    QSet<QPersistentModelIndex> checkedIndexes;
    mutable bool m_bCheckState = false;


    bool setData( const QModelIndex &index, const QVariant &value, int role /*= Qt::EditRole*/ );

private:
    QCache<qint64,QPixmap> *cache; //Cache for the pictures
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
//    qint64 size(const QModelIndex &index) const;

    mutable bool m_bFileLoading = false; //使用 mutable 关键字 const函数可修改该值
    mutable bool m_bFileLoadingNext = true; //使用 mutable 关键字 const函数可修改该值
};



#endif // MYQFILESYSTEMMODEL_H




