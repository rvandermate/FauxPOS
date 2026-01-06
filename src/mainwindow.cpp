#include "mainwindow.h"
#include "checkout.h"
#include "newitem.h"

QString price_to_str( double const price )
{
    return "$" + QString::number( price, 'f', 2 );
}

MainWindow::MainWindow()
{
    m_ui.setupUi( this );
    m_ui.listWidget->setStyleSheet( "QListWidget::item { height: 100px; }" );

    m_ui.lineEdit->setFocus();
    m_upcDb = std::make_unique< UpcItemDb >();
    connect( m_ui.lineEdit, &QLineEdit::editingFinished, [ this ] { enterItem( m_ui.lineEdit->text() ); } );
    connect( m_ui.checkout, &QPushButton::clicked, [ this ] {
        dialog::Checkout( price_to_str( _total_price ) ).exec();
        reset();
    } );
    connect( m_upcDb.get(), &UpcItemDb::itemLookupFinished, this, &MainWindow::onItemLookupFinished );
}

void MainWindow::reset()
{
    _total_price = 0;
    m_ui.total->setText( "Total: " + price_to_str( _total_price ) );
    m_ui.listWidget->clear();
    m_ui.lineEdit->clear();
    m_ui.lineEdit->setFocus();
}

QString MainWindow::barcode_to_item( QString const& barcode )
{
    m_db.beginGroup( barcode );
    auto const item_name{ m_db.value( "item_name", barcode ) };
    m_db.endGroup();
    return item_name.toString();
}

double MainWindow::price_for_item( QString const& barcode )
{
    m_db.beginGroup( barcode );
    auto const value{ m_db.value( "price", 1.00 ) };
    m_db.endGroup();
    return value.toDouble();
}

QByteArray MainWindow::image_for_item( QString const& barcode )
{
    m_db.beginGroup( barcode );
    auto const value{ m_db.value( "image", QByteArray() ) };
    m_db.endGroup();
    return value.toByteArray();
}

void MainWindow::enterItem( QString const& barcode )
{
    m_ui.lineEdit->clear();
    m_ui.lineEdit->setFocus();

    if( barcode.isEmpty() )
    {
        return;
    }

    // Check if item exists in local database
    if( m_db.childGroups().contains( barcode ) )
    {
        // Item exists locally, add it immediately
        auto price{ price_for_item( barcode ) };
        auto image{ image_for_item( barcode ) };
        _total_price += price;

        m_ui.total->setText( "Total: " + price_to_str( _total_price ) );

        auto item{ new QListWidgetItem };
        m_ui.listWidget->addItem( item );
        if( image.isEmpty() )
        {
            m_ui.listWidget->setItemWidget( item, new Item( barcode_to_item( barcode ), price_to_str( price ) ) );
        }
        else
        {
            m_ui.listWidget->setItemWidget( item, new Item( barcode_to_item( barcode ), price_to_str( price ), image ) );
        }
    }
    else
    {
        // Item not in local db, try UPC API
        m_upcDb->lookupItem( barcode );
    }
}

void MainWindow::onItemLookupFinished( QString const& barcode, ItemInfo const& info )
{
    if( info.found )
    {
        // API found the item - show NewItem dialog with pre-filled data from API
        if( QDialog::Accepted != dialog::NewItem( barcode, info, m_db ).exec() )
        {
            return;
        }
    }
    else
    {
        // API didn't find it - show dialog for manual entry
        if( QDialog::Accepted != dialog::NewItem( barcode, m_db ).exec() )
        {
            return;
        }
    }

    // Add the item to the transaction
    auto price{ price_for_item( barcode ) };
    auto image{ image_for_item( barcode ) };
    _total_price += price;

    m_ui.total->setText( "Total: " + price_to_str( _total_price ) );

    auto item{ new QListWidgetItem };
    m_ui.listWidget->addItem( item );
    if( image.isEmpty() )
    {
        m_ui.listWidget->setItemWidget( item, new Item( barcode_to_item( barcode ), price_to_str( price ) ) );
    }
    else
    {
        m_ui.listWidget->setItemWidget( item, new Item( barcode_to_item( barcode ), price_to_str( price ), image ) );
    }
}