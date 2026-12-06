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
		~LLMClient();

		// 向大模型发送请求
		void request(const std::string& path, const std::string& request_body);
		// 获取当前客户端是否正在工作（正在被占用）
		bool hasProcess(void);

		// 截断请求并等待其结束
		void stopRequest(void);

		// 获取当前客户端是否有新块
		bool hasChunk(void);
		// 获取新块
		const std::string popChunk(void);

		// 获取当前客户端是否有新块
		bool hasExtend(void);
		// 获取新块
		const std::string popExtend(void);

		// 获取状态码。发生错误
		int getResStatu(void);
		// 获取错误码
		int getErrorCode(void);
		// 获取错误信息
		const std::string& getErrorMessage(void);
	private:
		// 开始工作进程
		void startProcess(void);
		// 重置 Stop 状态
		void resetStop(void);
		// 启动 Stop 状态
		void setStop(void);

		// 查询是否应该停止工作
		bool shouldStop(void);

		// 结束工作状态，归位 Process
		void resetProcess(void);

		void setResStatu(int);
		void setErrorCode(int);

		// 向队列追加新块
		void pushChunk(const std::string& chunk);
		// 清空块队列
		void clearChunk(void);

		// 向队列追加新块
		void pushExtend(const std::string& extend);
		// 清空块队列
		void clearExtend(void);

		// 等待线程结束并在结束后销毁线程（如果线程存在的话）
		void joinThread(void);

		httplib::Client client_;
		const std::string keyMask_;

		std::atomic<bool> alive_ = false;

		std::unique_ptr<std::thread> threadRequest;

		std::atomic<int> res_ = 0;

		std::atomic<int> err_ = 0;

		std::queue<std::string> qChunk_;
		std::mutex mtxqChunk_;

		std::queue<std::string> qExtend_;
		std::mutex mtxqExtend_;

		std::atomic<bool> stop_ = false;

		struct StreamContext {
			const std::string prefix = "data: ";

			std::string bufRsp_ = "";
			size_t beg_ = 0;
		};

		// Post 回调 Functor
		class Receiver {
		public:
			Receiver(LLMClient& client, StreamContext& context);

			// 回调函数本体
			bool operator()(const char* data, size_t len);
			// 刷新缓冲区（清除最后一行，一般是非 SSE 的错误体）
			void flush(void);
		private:
			LLMClient& llmClient_;
			StreamContext& ctxStream_;
		};
	};
}
