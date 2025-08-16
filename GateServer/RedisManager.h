#pragma once
#include "const.h"

class RedisConnectPool {
public:
	RedisConnectPool(size_t poolSize, const char* host, int port, const char* password)
		: poolsize(poolSize), host(host), port(port), bool_stop(false) {
		for (size_t i = 0; i < poolsize; ++i) {
			auto* context = redisConnect(host, port);
			if (context == nullptr || context->err != 0) {
				if (context != nullptr) {
					redisFree(context);
				}
				continue;
			}

			auto reply = (redisReply*)redisCommand(context, "AUTH %s", password);
			if (reply->type == REDIS_REPLY_ERROR) {
				std::cout << "认证失败" << std::endl;
				//执行成功 释放redisCommand执行后返回的redisReply所占用的内存
				freeReplyObject(reply);
				continue;
			}

			//执行成功 释放redisCommand执行后返回的redisReply所占用的内存
			freeReplyObject(reply);
			std::cout << "认证成功" << std::endl;
			connections.push(context);
		}

	}

	~RedisConnectPool() {
		std::lock_guard<std::mutex> lock(mutex);
		while (!connections.empty()) {
			connections.pop();
		}
	}

	redisContext* getConnection() {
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
		auto* context = connections.front();
		connections.pop();
		return context;
	}

	void returnConnection(redisContext* context) {
		std::lock_guard<std::mutex> lock(mutex);
		if (bool_stop) {
			return;
		}
		connections.push(context);
		condition.notify_one();
	}

	void Close() {
		bool_stop = true;
		condition.notify_all();
	}

private:
	std::atomic<bool> bool_stop;
	size_t poolsize;
	const char* host;
	int port;
	std::queue<redisContext*> connections;
	std::mutex mutex;
	std::condition_variable condition;
};

class RedisManager : public Singleton<RedisManager>,
	public std::enable_shared_from_this<RedisManager>
{
	friend class Singleton<RedisManager>;
public:
	~RedisManager();
	bool Get(const std::string& key, std::string& value);
	bool Set(const std::string& key, const std::string& value);
	bool Auth(const std::string& password);
	bool LPush(const std::string& key, const std::string& value);
	bool LPop(const std::string& key, std::string& value);
	bool RPush(const std::string& key, const std::string& value);
	bool RPop(const std::string& key, std::string& value);
	bool HSet(const std::string& key, const std::string& hkey, const std::string& value);
	bool HSet(const char* key, const char* hkey, const char* hvalue, size_t hvaluelen);
	std::string HGet(const std::string& key, const std::string& hkey);
	bool Del(const std::string& key);
	bool ExistsKey(const std::string& key);
	void Close();
private:
	RedisManager();

	std::unique_ptr<RedisConnectPool> connect_pool;
};
