#include "newitem.h"
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>

namespace dialog
{
    NewItem::NewItem( QString const& barcode, QSettings& db ) :
        m_db{ db }
    {
        m_ui.setupUi( this );
        m_ui.barcode->setText( barcode );
        connect( this, &QDialog::accepted, [ this ] { Accepted(); } );
    }

    NewItem::NewItem( QString const& barcode, QString const& prefilledName, QSettings& db ) :
        m_db{ db }
    {
        m_ui.setupUi( this );
        m_ui.barcode->setText( barcode );
        m_ui.name->setText( prefilledName );
        connect( this, &QDialog::accepted, [ this ] { Accepted(); } );
    }

    NewItem::NewItem( QString const& barcode, ItemInfo const& info, QSettings& db ) :
        m_db{ db },
        m_imageData( info.image )
    {
        m_ui.setupUi( this );
        m_ui.barcode->setText( barcode );
        m_ui.name->setText( info.name );

        // Set price if available from API
        if( info.price > 0.0 )
        {
            m_ui.price->setValue( info.price );
        }

        // Display image if available
        if( !info.image.isEmpty() )
        {
            QPixmap pixmap;
            if( pixmap.loadFromData( info.image ) )
            {
                // Scale image to fit in dialog
                QPixmap scaledPixmap{ pixmap.scaledToWidth( 150, Qt::SmoothTransformation ) };

                // Add image label to layout
                auto imageLabel{ new QLabel };
                imageLabel->setPixmap( scaledPixmap );

                // Insert image label at the beginning of the form layout
                if( m_ui.formLayout )
                {
                    m_ui.formLayout->insertRow( 0, imageLabel );
                }
            }
        }

        connect( this, &QDialog::accepted, [ this ] { Accepted(); } );
    }

    void NewItem::Accepted()
    {
        m_db.beginGroup( m_ui.barcode->text() );
        if( auto const& name = m_ui.name->text(); !name.isEmpty() )
        {
            m_db.setValue( "item_name", m_ui.name->text() );
        }
        m_db.setValue( "price", m_ui.price->value() );

        // Save image data if available
        if( !m_imageData.isEmpty() )
        {
            m_db.setValue( "image", m_imageData );
        }

        m_db.endGroup();
        m_db.sync();
    }
}