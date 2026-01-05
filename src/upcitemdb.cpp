#include "upcitemdb.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>

UpcItemDb::UpcItemDb() :
    m_networkManager( std::make_unique< QNetworkAccessManager >() )
{
}

UpcItemDb::~UpcItemDb() = default;

void UpcItemDb::lookupItem( QString const& barcode )
{
    if( barcode.isEmpty() )
    {
        ItemInfo info;
        info.found = false;
        emit itemLookupFinished( barcode, info );
        return;
    }

    // Build UPC Item DB API URL
    QUrl url( "https://api.upcitemdb.com/prod/trial/lookup" );
    QUrlQuery query;
    query.addQueryItem( "upc", barcode );
    url.setQuery( query );

    QNetworkRequest request( url );
    request.setHeader( QNetworkRequest::UserAgentHeader, "FauxPOS/1.0" );

    auto reply{ m_networkManager->get( request ) };
    m_pendingRequests[ reply ] = barcode;

    connect( reply, &QNetworkReply::finished, this, &UpcItemDb::onReplyFinished );
}

void UpcItemDb::onReplyFinished()
{
    auto reply{ qobject_cast< QNetworkReply* >( sender() ) };
    if( !reply )
    {
        return;
    }

    QString barcode{ m_pendingRequests.value( reply ) };
    m_pendingRequests.remove( reply );

    ItemInfo info;
    info.found = false;

    if( reply->error() == QNetworkReply::NoError )
    {
        QByteArray responseData{ reply->readAll() };

        QJsonDocument doc{ QJsonDocument::fromJson( responseData ) };

        if( doc.isObject() )
        {
            QJsonObject root{ doc.object() };

            // Check if the API returned valid items array
            auto const items = root.value( "items" ).toArray();

            if( !items.isEmpty() )
            {
                QJsonObject item{ items[ 0 ].toObject() };
                info.name  = item.value( "title" ).toString();
                info.found = !info.name.isEmpty();

                // Extract price from first offer
                auto const offers = item.value( "offers" ).toArray();

                if( !offers.isEmpty() )
                {
                    QJsonObject firstOffer{ offers[ 0 ].toObject() };
                    info.price = firstOffer.value( "price" ).toDouble();
                }

                // Download first image
                auto const images = item.value( "images" ).toArray();

                if( !images.isEmpty() )
                {
                    QString imageUrl{ images[ 0 ].toString() };

                    if( !imageUrl.isEmpty() )
                    {
                        QUrl url{ imageUrl };
                        QNetworkRequest imgRequest{ url };
                        auto imgReply{ m_networkManager->get( imgRequest ) };
                        m_pendingImageRequests[ imgReply ] = qMakePair( barcode, info );

                        connect( imgReply, &QNetworkReply::finished, this, &UpcItemDb::onImageDownloadFinished );
                        reply->deleteLater();
                        return;
                    }
                }
            }
        }
    }
    else
    {
        qWarning() << "Network error during API call:" << reply->errorString();
    }

    reply->deleteLater();

    emit itemLookupFinished( barcode, info );
}

void UpcItemDb::onImageDownloadFinished()
{
    auto reply{ qobject_cast< QNetworkReply* >( sender() ) };
    if( !reply )
    {
        qWarning() << "Image download reply is null!";
        return;
    }

    auto pending{ m_pendingImageRequests.value( reply ) };
    m_pendingImageRequests.remove( reply );

    if( reply->error() == QNetworkReply::NoError )
    {
        QByteArray imageData{ reply->readAll() };
        pending.second.image = imageData;
    }
    else
    {
        qWarning() << "Image download error:" << reply->errorString();
    }

    reply->deleteLater();

    emit itemLookupFinished( pending.first, pending.second );
}
