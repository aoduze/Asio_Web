#include <vector>
#include <boost/asio.hpp>
#include "Singleton.h"
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>


class AsioIOServicePool : public Singleton<AsioIOServicePool> {
	friend Singleton<AsioIOServicePool>;
public:
	~AsioIOServicePool();
	AsioIOServicePool(const AsioIOServicePool&) = delete;
	AsioIOServicePool operator=(const AsioIOServicePool&) = delete;
	boost::asio::io_context& GetIOService();
	void Stop();
private:
	AsioIOServicePool(std::size_t size = 2);
	std::vector<boost::asio::io_context> _ioServices;
	std::vector<boost::asio::executor_work_guard<boost::asio::io_context::executor_type>> _works;
	std::vector<std::thread> _threads;
	std::size_t _nextIOService;			// Ïß³Ì±àºÅ
};