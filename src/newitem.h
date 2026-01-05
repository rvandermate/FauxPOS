#pragma once
#include "ui_new_item.h"
#include "upcitemdb.h"
#include <QDialog>
#include <QSettings>

namespace dialog
{
    struct NewItem : QDialog
    {
        NewItem( QString const& barcode, QSettings& db );
        NewItem( QString const& barcode, QString const& prefilledName, QSettings& db );
        NewItem( QString const& barcode, ItemInfo const& info, QSettings& db );
        void Accepted();

        Ui::NewItem m_ui{};
        QSettings& m_db;
        QByteArray m_imageData; // Store image from API
    };
}