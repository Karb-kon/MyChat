#pragma once
#include <grpcpp/grpcpp.h>
#include "message.grpc.pb.h"
#include "const.h"
#include "Singleton.h"
using grpc::Channel;
using grpc::Status;
using grpc::ClientContext;

using message::GetVerifyReq;
using message::GetVerifyRsp;
using message::VerifyService;

class RPCConnectionPool {
public:
	RPCConnectionPool(size_t poolSize, std::string host, std::string port);
	~RPCConnectionPool();

	std::unique_ptr<VerifyService::Stub> getConnection();
	void returnConnection(std::unique_ptr<VerifyService::Stub> context);
	void Close();

private:
	size_t poolsize;
	std::atomic<bool> bool_stop;
	std::string host;
	std::string port;
	std::queue<std::unique_ptr<VerifyService::Stub>> connections;
	std::mutex mutex;
	std::condition_variable condition;
};

class VerifyGrpcClient :public Singleton<VerifyGrpcClient>
{
	friend class Singleton<VerifyGrpcClient>;
public:

	GetVerifyRsp GetVerifyCode(std::string email);

private:
	VerifyGrpcClient();
	std::unique_ptr<RPCConnectionPool> pool;
};

