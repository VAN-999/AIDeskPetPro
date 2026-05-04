/********************************************************************************
** Form generated from reading UI file 'infomodule.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_INFOMODULE_H
#define UI_INFOMODULE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_InfoModule
{
public:
    QTextBrowser *textNews;
    QPushButton *btnReadNews;
    QPushButton *btnReceiveLetter;
    QLineEdit *lineEditTask;
    QPushButton *btnAddTask;
    QListWidget *listTasks;
    QPushButton *btnAiBreakdown;
    QPushButton *btnAiAsk;
    QPushButton *btnAiPlan;
    QGroupBox *groupBox;
    QLineEdit *editStudyTime;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *editFocusTime;
    QLineEdit *editWeakSubject;
    QPushButton *btnSavePrefs;
    QPushButton *btnCheckDelay;

    void setupUi(QWidget *InfoModule)
    {
        if (InfoModule->objectName().isEmpty())
            InfoModule->setObjectName("InfoModule");
        InfoModule->resize(669, 608);
        textNews = new QTextBrowser(InfoModule);
        textNews->setObjectName("textNews");
        textNews->setGeometry(QRect(10, 10, 271, 171));
        btnReadNews = new QPushButton(InfoModule);
        btnReadNews->setObjectName("btnReadNews");
        btnReadNews->setGeometry(QRect(10, 200, 81, 21));
        btnReceiveLetter = new QPushButton(InfoModule);
        btnReceiveLetter->setObjectName("btnReceiveLetter");
        btnReceiveLetter->setGeometry(QRect(110, 200, 81, 21));
        lineEditTask = new QLineEdit(InfoModule);
        lineEditTask->setObjectName("lineEditTask");
        lineEditTask->setGeometry(QRect(330, 200, 181, 21));
        btnAddTask = new QPushButton(InfoModule);
        btnAddTask->setObjectName("btnAddTask");
        btnAddTask->setGeometry(QRect(330, 240, 80, 18));
        listTasks = new QListWidget(InfoModule);
        listTasks->setObjectName("listTasks");
        listTasks->setGeometry(QRect(330, 10, 281, 171));
        btnAiBreakdown = new QPushButton(InfoModule);
        btnAiBreakdown->setObjectName("btnAiBreakdown");
        btnAiBreakdown->setGeometry(QRect(330, 270, 80, 18));
        btnAiAsk = new QPushButton(InfoModule);
        btnAiAsk->setObjectName("btnAiAsk");
        btnAiAsk->setGeometry(QRect(10, 240, 80, 18));
        btnAiPlan = new QPushButton(InfoModule);
        btnAiPlan->setObjectName("btnAiPlan");
        btnAiPlan->setGeometry(QRect(110, 240, 80, 18));
        groupBox = new QGroupBox(InfoModule);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(30, 290, 261, 191));
        editStudyTime = new QLineEdit(groupBox);
        editStudyTime->setObjectName("editStudyTime");
        editStudyTime->setGeometry(QRect(130, 20, 113, 20));
        label = new QLabel(groupBox);
        label->setObjectName("label");
        label->setGeometry(QRect(30, 20, 40, 12));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(30, 70, 40, 12));
        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(30, 110, 40, 12));
        editFocusTime = new QLineEdit(groupBox);
        editFocusTime->setObjectName("editFocusTime");
        editFocusTime->setGeometry(QRect(130, 70, 113, 20));
        editWeakSubject = new QLineEdit(groupBox);
        editWeakSubject->setObjectName("editWeakSubject");
        editWeakSubject->setGeometry(QRect(130, 110, 113, 20));
        btnSavePrefs = new QPushButton(groupBox);
        btnSavePrefs->setObjectName("btnSavePrefs");
        btnSavePrefs->setGeometry(QRect(90, 160, 80, 18));
        btnCheckDelay = new QPushButton(InfoModule);
        btnCheckDelay->setObjectName("btnCheckDelay");
        btnCheckDelay->setGeometry(QRect(330, 300, 80, 18));

        retranslateUi(InfoModule);

        QMetaObject::connectSlotsByName(InfoModule);
    } // setupUi

    void retranslateUi(QWidget *InfoModule)
    {
        InfoModule->setWindowTitle(QCoreApplication::translate("InfoModule", "Form", nullptr));
        btnReadNews->setText(QCoreApplication::translate("InfoModule", "\350\257\273\345\217\226\346\226\260\351\227\273", nullptr));
        btnReceiveLetter->setText(QCoreApplication::translate("InfoModule", "\346\250\241\346\213\237\346\224\266\344\277\241", nullptr));
        lineEditTask->setText(QString());
        lineEditTask->setPlaceholderText(QCoreApplication::translate("InfoModule", "\350\257\267\350\276\223\345\205\245\346\226\207\346\234\254......", nullptr));
        btnAddTask->setText(QCoreApplication::translate("InfoModule", "\346\267\273\345\212\240\344\273\273\345\212\241", nullptr));
        btnAiBreakdown->setText(QCoreApplication::translate("InfoModule", "AI\346\213\206\350\247\243\344\273\273\345\212\241", nullptr));
        btnAiAsk->setText(QCoreApplication::translate("InfoModule", "AI\351\227\256\347\255\224", nullptr));
        btnAiPlan->setText(QCoreApplication::translate("InfoModule", "AI\350\247\204\345\210\222", nullptr));
        groupBox->setTitle(QCoreApplication::translate("InfoModule", "\345\255\246\344\271\240\345\201\217\345\245\275", nullptr));
        label->setText(QCoreApplication::translate("InfoModule", "\345\255\246\344\271\240\346\227\266\346\256\265", nullptr));
        label_2->setText(QCoreApplication::translate("InfoModule", "\344\270\223\346\263\250\346\227\266\351\225\277", nullptr));
        label_3->setText(QCoreApplication::translate("InfoModule", "\350\226\204\345\274\261\347\247\221\347\233\256", nullptr));
        btnSavePrefs->setText(QCoreApplication::translate("InfoModule", "\344\277\235\345\255\230\345\201\217\345\245\275", nullptr));
        btnCheckDelay->setText(QCoreApplication::translate("InfoModule", "\346\213\226\345\273\266\346\243\200\346\265\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class InfoModule: public Ui_InfoModule {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_INFOMODULE_H
