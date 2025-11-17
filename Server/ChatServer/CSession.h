#pragma once
#include <boost/asio.hpp>
#include <string>
#include <vector>
#include <memory>
#include <thread>
#include "CServer.h"
#include "Singleton.h"
#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast.hpp>

class CSession : public std::enable_shared_from_this<CSession> {
	friend Singleton<CSession>;
public:
	~CSession();
	void Start();
	void Close();
	void AsyncReadHead(int);
	void AsyncReadBody(int);
private:
	CSession();
	std::mutex _mtx;
	CServer* _server;
	void AsyncReadfull(std::size_t, std::function<void(const boost::system::error_code&, std::size_t)> handler);
	void AsyncReadLen(std::size_t, std::size_t total_len, std::function<void(const boost::system::error_code&, std::size_t)> handler);
};