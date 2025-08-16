#include "VerifyGrpcClient.h"
#include "ConfigManager.h"

//RPCConnectionPool类实现
RPCConnectionPool::RPCConnectionPool(size_t poolSize, std::string host, std::string port)
	: poolsize(poolSize), host(host), port(port), bool_stop(false) {
	for (size_t i = 0; i < poolsize; ++i) {

		std::shared_ptr<Channel> channel =
			grpc::CreateChannel(host + ":" + port, grpc::InsecureChannelCredentials());

		connections.push(VerifyService::NewStub(channel));
	}
}

RPCConnectionPool::~RPCConnectionPool() {
	std::lock_guard<std::mutex> lock(mutex);
	Close();
	while (!connections.empty()) {
		connections.pop();
	}
}

std::unique_ptr<VerifyService::Stub> RPCConnectionPool::getConnection() {
	std::unique_lock<std::mutex> lock(mutex);
	condition.wait(lock, [this] {
		if (bool_stop) {
			return true;
		}
		return !connections.empty();
		});
	//如果停止则直接返回空指针
	if (bool_stop) {
		return  nullptr;
	}
	auto context = std::move(connections.front());
	connections.pop();
	return context;
}

void RPCConnectionPool::returnConnection(std::unique_ptr<VerifyService::Stub> context) {
	std::lock_guard<std::mutex> lock(mutex);
	if (bool_stop) {
		return;
	}
	connections.push(std::move(context));
	condition.notify_one();
}

void RPCConnectionPool::Close() {
	bool_stop = true;
	condition.notify_all();
}

//VerifyGrpcClient类实现
VerifyGrpcClient::VerifyGrpcClient() {
	auto& gCfgManager = ConfigManager::Inst();
	std::string host = gCfgManager["VerifyServer"]["Host"];
	std::string port = gCfgManager["VerifyServer"]["Port"];
	pool.reset(new RPCConnectionPool(5, host, port));
}

GetVerifyRsp VerifyGrpcClient::GetVerifyCode(std::string email) {
		ClientContext context;
		GetVerifyRsp response;
		GetVerifyReq request;
		request.set_email(email);
		auto stub = pool->getConnection();

		Status status = stub->GetVerifyCode(&context, request, &response);

		if (status.ok()) {
			pool->returnConnection(std::move(stub));
			return response;
		}
		else {
			pool->returnConnection(std::move(stub));
			response.set_error(ErrorCodes::RPCFailed);
			return response;
		}
	}