#pragma once
#include <httplib.h>
#include <mutex>
#include <queue>

namespace SPLLM {
	// LLM 通讯客户端
	class LLMClient {
	public:
		LLMClient(std::string base_url,std::string api_key);

		// 向大模型发送请求
		void request(std::string request_body);
		// 获取当前客户端是否正在工作（正在被占用）
		bool hasProcess(void);

		// 截断请求
		void stopRequest(void);

		// 获取当前客户端是否有新块
		bool hasChunk(void);
		// 获取新块
		std::string popChunk(void);
	private:
		httplib::Client client_;
		std::string apikey_;

		bool alive_ = false;
		std::mutex mtxAlive_;

		std::queue<std::string> queueChunk;
		std::mutex mtxqChunk_;

		bool stop_ = false;
		std::mutex mtxStop_;
	};
}
