#include "registdialog.h"
#include "ui_registdialog.h"
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include "HttpMgr.h"

RegistDialog::RegistDialog(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RegistDialog)
{
    ui->setupUi(this);
    // 成功到达了这里
    connect(HttpMgr::GetInstance().get(), &HttpMgr::sig_reg_mod_finish, this, &RegistDialog::slot_reg_mod_finish);
}

RegistDialog::~RegistDialog()
{
    delete ui;
}

void RegistDialog::on_email_button_clicked()
{
    auto email = ui -> email_edit -> text();
    // 正则
    QRegularExpression regex(R"((\w+)(\.|_)?(\w*)@(\w+)(\.(\w+))+)");
    bool match = regex.match(email).hasMatch();
    if(match) {
        // 发送http请求
    } else {
        showTip(tr("邮箱地址不正确"),false);
    }
}

void RegistDialog::showTip(QString str, bool b_ok)
{
    if(b_ok){
         ui->error_tip->setProperty("state","err");
    }else{
        ui->error_tip->setProperty("state","normal");
    }

    ui->error_tip->setText(str);

}
// 解析回包的json
void RegistDialog::slot_reg_mod_finish(ReqId id, QString res, ErrorCodes err)
{
    if(err != ErrorCodes::SUCCESS){
            showTip(tr("网络请求错误"),false);
            return;
        }

    // 解析json
    QJsonDocument jsonDoc = QJsonDocument::fromJson(res.toUtf8());
    // 解析出错
    if(jsonDoc.isNull()) {
        showTip(tr("json解析错误"),false);
        return;
    }
    if(!jsonDoc.isObject()){
            showTip(tr("json解析错误"),false);
            return;
        }

    QJsonObject jsonObj = jsonDoc.object();

    _handlers[id](jsonDoc.object());

    return;
}

void RegistDialog::initHttpHandlers()
{
    // 回包
    // 至此，我们注册好了大概的逻辑
    _handlers.insert(ReqId::ID_GET_VARIFY_CODE, [this](QJsonObject jsonObj){
            int error = jsonObj["error"].toInt();
            if(error != ErrorCodes::SUCCESS){
                showTip(tr("参数错误"),false);
                return;
            }
            auto email = jsonObj["email"].toString();
            showTip(tr("验证码已发送到邮箱，注意查收"), true);
            qDebug()<< "email is " << email ;
        });
}
