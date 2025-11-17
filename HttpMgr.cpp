#include "HttpMgr.h"

HttpMgr::HttpMgr() {
    connect(this, &HttpMgr::sig_http_finish, this, &HttpMgr::slot_http_finish);
}

void HttpMgr::PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod) {
    //1. 将json数据序列化
    //2. 构造请求
    //3. 发送请求
    //4. 设置信号和槽
    QByteArray data = QJsonDocument(json).toJson();
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
    request.setHeader(QNetworkRequest::ContentLengthHeader,QByteArray::number(data.length()));
    //发送请求
    auto self = shared_from_this();
    QNetworkReply * reply = _manager.post(request, data);
    QObject::connect(reply, &QNetworkReply::finished, [reply, self, req_id, mod]() {
        if(reply -> error() != QNetworkReply::NoError) {
            qDebug() << reply -> errorString();
            emit self -> sig_http_finish(req_id, "",ErrorCodes::ERR_NETWORK, mod);
            reply -> deleteLater();
            return;
        }

        // 如果没错的话，我们读回请求
        QString res = reply -> readAll();

        // success,emit singal
        emit self -> sig_http_finish(req_id, res, ErrorCodes::SUCCESS, mod);
        reply -> deleteLater();
        return ;
    });
}

// 发送完毕我们触发sig_reg_mod_finish
void HttpMgr::slot_http_finish(ReqId id, QString res, ErrorCodes errcode, Modules mod) {
    if (mod == Modules::REGISTERMOD) {
        emit sig_reg_mod_finish(id, res, errcode);
    }
}
