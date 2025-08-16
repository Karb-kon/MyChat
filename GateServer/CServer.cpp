#include "CServer.h"
#include "AsioIOServicePool.h"

CServer::CServer(boost::asio::io_context& ioc, unsigned short& port)
	:_ioc(ioc),_acceptor(ioc,tcp::endpoint(tcp::v4(),port))
{ }

void CServer::Start() 
{
	auto self = shared_from_this();

	auto& io_context = AsioIOServicePool::GetInstance()->GetIOService();
	std::shared_ptr<HttpConnection> new_connection = std::make_shared<HttpConnection>(io_context);
	_acceptor.async_accept(new_connection->GetSocket(), [self, new_connection](beast::error_code ec)
		{
			try 
			{
				if (ec)	//出错放弃该连接，继续监听其他链接
				{
					self->Start();
					return;
				}

				//处理新链接，HttpConnection类管理新连接
				new_connection->Start();

				//继续监听
				self->Start();
			}
			catch (std::exception& exp)
			{
				std::cout << "exception is " << exp.what() << std::endl;
				self->Start();
			}
		});
}
