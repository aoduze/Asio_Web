#include "AsioIOServicePool.h"
#include <iostream>

AsioIOServicePool::AsioIOServicePool(std::size_t size) : _ioServices(size), _works(size), _nextIOService(size){
    for (std::size_t i = 0; i < size; ++i) {
        _works.emplace_back(boost::asio::make_work_guard(_ioServices[i]));
    }

    // 手动启动io_context
    for (std::size_t i = 0; i < _ioServices.size(); ++i) {
        _threads.emplace_back([this, i]() {
            _ioServices[i].run();
            });
    }
}

boost::asio::io_context& AsioIOServicePool::GetIOService() {
	auto& Service = _ioServices[_nextIOService];
    if (_nextIOService == _ioServices.size()) {
        _nextIOService = 0;
    }
    return Service;
}

AsioIOServicePool::~AsioIOServicePool() {
    Stop();
}

void AsioIOServicePool::Stop() {
    _works.clear();

	// 对每一个 io_service 调用 stop
    for (auto& service : _ioServices) {
        service.stop();
    }

	// 等待所有线程完成删除
    for (auto& t : _threads) {
        if (t.joinable()) {
            t.join();
        }
    }
}
