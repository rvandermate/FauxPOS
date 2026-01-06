#include "ui_mainwindow.h"
#include "upcitemdb.h"
#include <QHBoxLayout>
#include <QMainWindow>
#include <QSettings>
#include <QSpacerItem>
#include <memory>

struct MainWindow : QMainWindow
{
    Q_OBJECT

public:
    MainWindow();

private:
    void enterItem( QString const& barcode );
    void onItemLookupFinished( QString const& barcode, ItemInfo const& info );
    QString barcode_to_item( QString const& barcode );
    double price_for_item( QString const& barcode );
    QByteArray image_for_item( QString const& barcode );
    void reset();

    double _total_price{};
    Ui::MainWindow m_ui{};
    QSettings m_db{ "VanderGear", "FauxPOS" };
    std::unique_ptr< UpcItemDb > m_upcDb;

    struct Item : QWidget
    {
        Item( QString name, QString price ) :
            _name( std::move( name ) ),
            _price( std::move( price ) )
        {
            auto layout{ new QHBoxLayout{ this } };
            layout->addWidget( new QLabel( _name ) );
            layout->addItem( new QSpacerItem( 10, 10, QSizePolicy::Expanding ) );
            layout->addWidget( new QLabel( _price ) );
            setLayout( layout );
        }

        Item( QString name, QString price, QByteArray const& imageData ) :
            _name( std::move( name ) ),
            _price( std::move( price ) )
        {
            auto layout{ new QHBoxLayout{ this } };

            // Add image if available
            if( !imageData.isEmpty() )
            {
                QPixmap pixmap;
                if( pixmap.loadFromData( imageData ) )
                {
                    QPixmap scaledPixmap{ pixmap.scaledToHeight( 80, Qt::SmoothTransformation ) };
                    auto imageLabel{ new QLabel };
                    imageLabel->setPixmap( scaledPixmap );
                    layout->addWidget( imageLabel );
                }
            }

            layout->addWidget( new QLabel( _name ) );
            layout->addItem( new QSpacerItem( 10, 10, QSizePolicy::Expanding ) );
            layout->addWidget( new QLabel( _price ) );
            setLayout( layout );
        }

    private:
        QString _name;
        QString _price;
    };
};