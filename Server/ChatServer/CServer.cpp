#include "CServer.h"
#include <iostream>
#include "AsioIOServicePool.h"

// 监听连接
CServer::CServer(boost::asio::io_context& io_context, short port) : _io_context(io_context), _port(port),
_acceptor(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) {
	std::cout << "Server start success , listen on port" << std::endl;
	StartAccept();
}

void CServer::StartAccept() {
	auto &io_context = AsioIOServicePool::GetInstance()->GetIOService();
	std::shared_ptr<CSession> new_session = std::make_shared<CSession>(io_context, this);
	// 异步接受连接
	_acceptor.async_accept(new_session->GetSocket(), boost::bind(&CServer::HandleAccept, this, new_session, placeholders::_1));

}

void CServer::HandleAccept(std::shared_ptr<CSession> session, const boost::system::error_code& error) {
	if (!error) {
		session->Start();
		std::lock_guard<std::mutex> lock(_mutex);
		_session.insert(std::make_pair(new_session->GetUuid(), new_session));
	}
	else {
		std::cout << "session accept failed, error is " << error.what() << std::endl;
	}
	StartAccept();
}
