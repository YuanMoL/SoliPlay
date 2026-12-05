#include <llm/llm_client.h>

namespace SPLLM {
	

	const std::string maskKey(const std::string& api_key) {
		return api_key.substr(0, 7) + "****" + api_key.substr(api_key.size() - 4);
	}

	// LLM 通讯客户端
	LLMClient::LLMClient(const std::string& base_url, const std::string& api_key) : client_(base_url), keyMask_(maskKey(api_key)) {
		client_.set_bearer_token_auth(api_key);
	}

	// 向大模型发送请求（默认 Chat Completions 接口）
	void LLMClient::request(const std::string& path, const std::string& request_body) {
		// 没写完
		if (hasProcess()) return;

		if (threadRequest) {
			if (threadRequest->joinable()) threadRequest->join();
			threadRequest.reset();
		}

		startProcess();
		resetStop();

		// SSE Post 线程
		threadRequest = std::make_unique<std::thread>([this](std::string path, std::string request_body) {
			/*
			线程主函数
			*/

			httplib::Headers headers = {
				{"Accept", "text/event-stream"},
				{"Cache-Control", "no-cache"}
			};

			// 全局缓冲区与 SSE 前缀
			Receiver receiver(*this);

			auto res = client_.Post(path, headers, request_body, "application/json", receiver);

			resetProcess();
			}, path, request_body);
	}

	/*
	Process 状态管理
	*/

	// 开始工作进程
	void LLMClient::startProcess(void) {
		std::lock_guard<std::mutex> lock(mtxAlive_);
		alive_ = true;
	}

	// 获取当前客户端是否正在工作（正在被占用）
	bool LLMClient::hasProcess(void) {
		std::lock_guard<std::mutex> lock(mtxAlive_);
		return alive_;
	}

	// 结束工作状态，归位 Process
	void LLMClient::resetProcess(void) {
		std::lock_guard<std::mutex> lock(mtxAlive_);
		alive_ = false;
	}

	/*
	Stop 请求管理
	*/

	// 重置 Stop 状态
	void LLMClient::resetStop(void) {
		std::lock_guard<std::mutex> lock(mtxStop_);
		stop_ = false;
	}

	// 截断请求
	void LLMClient::stopRequest(void) {
		std::lock_guard<std::mutex> lock(mtxStop_);
		stop_ = true;
	}

	// 查询是否应该停止工作
	bool LLMClient::shouldStop(void) {
		std::lock_guard<std::mutex> lock(mtxStop_);
		return stop_;
	}

	/*
	Chunk 块队列管理
	*/

	// 获取当前客户端是否有新块
	bool LLMClient::hasChunk(void) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		return qChunk.empty();
	}

	// 获取新块
	const std::string LLMClient::popChunk(void) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		std::string chunk = qChunk.front();
		qChunk.pop();
		return chunk;
	}

	// 向队列追加新块
	void LLMClient::pushChunk(const std::string& chunk) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		qChunk.push(chunk);
	}

	/*
	Post 回调 Functor
	*/

	LLMClient::Receiver::Receiver(LLMClient& client) : llmClient_(client) {
		bufRsp_.clear();
		beg_ = 0;
	}

	// 回调函数本体
	bool LLMClient::Receiver::operator()(const char* data, size_t len) {
		// 没写完
		if (llmClient_.shouldStop()) return false;

		bufRsp_.append(data, len);

		if (bufRsp_.size() + len > 8192) {
			bufRsp_.erase(0, beg_);
			beg_ = 0;
		}

		size_t pos = 0;
		while ((pos = bufRsp_.find('\n', beg_)) != std::string::npos) {
			std::string line = bufRsp_.substr(0, pos);
			beg_ = pos + 1;

			if (!line.empty() && (line.back() == '\r')) line.pop_back();

			if (line.empty() || line[0] == ':') continue;

			if (line.compare(0, prefix.length(), prefix) != 0) continue;

			std::string dataContent = line.substr(prefix.length());

			if (dataContent == "[DONE]") return true;

			llmClient_.pushChunk(dataContent);
		}

		return true;
	}
}
