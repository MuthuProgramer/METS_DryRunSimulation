/********************************************************************************
** Form generated from reading UI file 'dp_aspj_map.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DP_ASPJ_MAP_H
#define UI_DP_ASPJ_MAP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_dp_aspj_map
{
public:
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout_3;
    QGridLayout *gridLayout_8;
    QGridLayout *dp_aspj_flightmap;
    QTableWidget *tbw_emitterTrack_Report;

    void setupUi(QWidget *dp_aspj_map)
    {
        if (dp_aspj_map->objectName().isEmpty())
            dp_aspj_map->setObjectName(QString::fromUtf8("dp_aspj_map"));
        dp_aspj_map->resize(1227, 708);
        gridLayout = new QGridLayout(dp_aspj_map);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        scrollArea = new QScrollArea(dp_aspj_map);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1207, 688));
        gridLayout_3 = new QGridLayout(scrollAreaWidgetContents);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_8 = new QGridLayout();
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        dp_aspj_flightmap = new QGridLayout();
        dp_aspj_flightmap->setObjectName(QString::fromUtf8("dp_aspj_flightmap"));

        gridLayout_8->addLayout(dp_aspj_flightmap, 0, 0, 1, 1);

        tbw_emitterTrack_Report = new QTableWidget(scrollAreaWidgetContents);
        tbw_emitterTrack_Report->setObjectName(QString::fromUtf8("tbw_emitterTrack_Report"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(tbw_emitterTrack_Report->sizePolicy().hasHeightForWidth());
        tbw_emitterTrack_Report->setSizePolicy(sizePolicy);
        tbw_emitterTrack_Report->setMaximumSize(QSize(16777215, 192));

        gridLayout_8->addWidget(tbw_emitterTrack_Report, 1, 0, 1, 1);


        gridLayout_3->addLayout(gridLayout_8, 0, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout->addWidget(scrollArea, 0, 0, 1, 1);


        retranslateUi(dp_aspj_map);

        QMetaObject::connectSlotsByName(dp_aspj_map);
    } // setupUi

    void retranslateUi(QWidget *dp_aspj_map)
    {
        dp_aspj_map->setWindowTitle(QCoreApplication::translate("dp_aspj_map", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dp_aspj_map: public Ui_dp_aspj_map {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DP_ASPJ_MAP_H
