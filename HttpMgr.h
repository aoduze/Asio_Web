#ifndef HTTPMGR_H
#define HTTPMGR_H

#include "singleton.h"
#include <QString>
#include <QUrl>
#include <QObject>
#include <QNetworkAccessManager>
#include "global.h"
#include <memory>
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkReply>

class HttpMgr:public QObject, public Singleton<HttpMgr>,
        public std::enable_shared_from_this<HttpMgr>
{
    Q_OBJECT

public:
    // 请求函数
    void PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod);
    ~HttpMgr() {}
private:
    // 单例
    friend class Singleton<HttpMgr>;
    HttpMgr();

    // 类似异步调度器
    QNetworkAccessManager _manager;

    void slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);

signals:
    // 触发
    void sig_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod);
    // 触发到注册模块
    void sig_reg_mod_finish(ReqId id, QString res, ErrorCodes err);
};

#endif // HTTPMGR_H
