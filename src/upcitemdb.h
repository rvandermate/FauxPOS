#pragma once

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QObject>
#include <QString>
#include <memory>

struct ItemInfo
{
    QString name;
    double price = 0.0;
    bool found   = false;
    QByteArray image; // Raw image data (PNG, JPG, etc.)
};

class UpcItemDb : public QObject
{
    Q_OBJECT

public:
    UpcItemDb();
    ~UpcItemDb();

    // Async lookup - emits itemLookupFinished when done
    void lookupItem( QString const& barcode );

signals:
    void itemLookupFinished( QString barcode, ItemInfo info );

private slots:
    void onReplyFinished();
    void onImageDownloadFinished();

private:
    std::unique_ptr< QNetworkAccessManager > m_networkManager;
    QMap< QNetworkReply*, QString > m_pendingRequests;
    QMap< QNetworkReply*, QPair< QString, ItemInfo > > m_pendingImageRequests;
};
