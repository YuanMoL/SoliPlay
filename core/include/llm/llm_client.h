#pragma once
#include <httplib.h>
#include <mutex>
#include <queue>
#include <thread>
#include <memory>

namespace SPLLM {
	// LLM 通讯客户端
	class LLMClient {
	public:
		LLMClient(const std::string& base_url, const std::string& api_key);

		// 向大模型发送请求
		void request(const std::string& path, const std::string& request_body);
		// 获取当前客户端是否正在工作（正在被占用）
		bool hasProcess(void);

		// 截断请求
		void stopRequest(void);

		// 获取当前客户端是否有新块
		bool hasChunk(void);
		// 获取新块
		const std::string popChunk(void);
	private:
		// 开始工作进程
		void startProcess(void);
		// 重置 Stop 状态
		void resetStop(void);

		// 查询是否应该停止工作
		bool shouldStop(void);

		// 结束工作状态，归位 Process
		void resetProcess(void);

		// 向队列追加新块
		void pushChunk(const std::string& chunk);

		httplib::Client client_;
		const std::string keyMask_;

		bool alive_ = false;
		std::mutex mtxAlive_;

		std::unique_ptr<std::thread> threadRequest;

		std::queue<std::string> qChunk;
		std::mutex mtxqChunk_;

		bool stop_ = false;
		std::mutex mtxStop_;

		// Post 回调 Functor
		class Receiver {
		public:
			Receiver(LLMClient& client);

			// 回调函数本体
			bool operator()(const char* data, size_t len);
		private:
			LLMClient& llmClient_;
			const std::string prefix = "data: ";

			std::string bufRsp_ = "";
			size_t beg_ = 0;
		};
	};
}
