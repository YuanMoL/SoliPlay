#include <llm/llm_client.h>
#include <nlohmann/json.hpp>

#include <log_system.h>

namespace SPLLM {
	

	const std::string maskKey(const std::string& api_key) {
		return api_key.substr(0, 7) + "****" + api_key.substr(api_key.size() - 4);
	}

	// LLM 通讯客户端
	LLMClient::LLMClient(const std::string& base_url, const std::string& api_key) : client_(base_url), keyMask_(maskKey(api_key)) {
		client_.set_bearer_token_auth(api_key);
	}

	LLMClient::~LLMClient() {
		stopRequest();
	}

	// 向大模型发送请求（默认 Chat Completions 接口）
	void LLMClient::request(const std::string& path, const std::string& request_body) {
		if (hasProcess()) return;

		joinThread();

		startProcess();
		resetStop();

		clearChunk();
		clearExtend();

		setResStatu(0);
		setErrorCode(0);

		// SSE Post 线程
		threadRequest = std::make_unique<std::thread>([this](std::string path, std::string request_body) {
			/*
			线程主函数
			*/

			httplib::Headers headers = {
				{"Accept", "text/event-stream"},
				{"Cache-Control", "no-cache"}
			};

			// 流式传输上下文
			StreamContext ctx;

			// 回调函数 Functor 实例
			Receiver receiver(*this, ctx);

			auto res = client_.Post(path, headers, request_body, "application/json", std::move(receiver));

			receiver.flush();

			if (!res) setErrorCode((int)res.error());
			else setResStatu(res->status);

			resetProcess();
			}, path, request_body);
	}

	/*
	Process 状态管理
	*/

	// 开始工作进程
	void LLMClient::startProcess(void) {
		alive_ = true;
	}

	// 获取当前客户端是否正在工作（正在被占用）
	bool LLMClient::hasProcess(void) {
		return alive_;
	}

	// 结束工作状态，归位 Process
	void LLMClient::resetProcess(void) {
		alive_ = false;
	}

	/*
	Stop 请求管理
	*/

	// 重置 Stop 状态
	void LLMClient::resetStop(void) {
		stop_ = false;
	}

	// 启动 Stop 状态
	void LLMClient::setStop(void) {
		stop_ = true;
	}

	// 截断请求
	void LLMClient::stopRequest(void) {
		setStop();
		joinThread();

		// 清除队列（beta）
		clearChunk();
		clearExtend();
	}

	// 查询是否应该停止工作
	bool LLMClient::shouldStop(void) {
		return stop_;
	}

	/*
	返回状态码
	*/

	int LLMClient::getResStatu(void) {
		return res_;
	}

	void LLMClient::setResStatu(int res) {
		res_ = res;
	}

	/*
	通讯错误码
	*/

	int LLMClient::getErrorCode(void) {
		return err_;
	}

	void LLMClient::setErrorCode(int err) {
		err_ = err;
	}

	/*
	Chunk 块队列管理
	*/

	// 获取当前客户端是否有新块
	bool LLMClient::hasChunk(void) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		return !qChunk_.empty();
	}

	// 获取新块
	const std::string LLMClient::popChunk(void) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		std::string chunk = qChunk_.front();
		qChunk_.pop();
		return chunk;
	}

	// 向队列追加新块
	void LLMClient::pushChunk(const std::string& chunk) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		qChunk_.push(chunk);
	}

	// 清空块队列
	void LLMClient::clearChunk(void) {
		std::lock_guard<std::mutex> lock(mtxqChunk_);
		qChunk_ = std::queue<std::string>{};
	}

	/*
	Extend 拓展块队列管理
	*/

	// 获取当前客户端是否有新拓展块
	bool LLMClient::hasExtend(void) {
		std::lock_guard<std::mutex> lock(mtxqExtend_);
		return !qExtend_.empty();
	}

	// 获取新拓展块
	const std::string LLMClient::popExtend(void) {
		std::lock_guard<std::mutex> lock(mtxqExtend_);
		std::string extend = qExtend_.front();
		qExtend_.pop();
		return extend;
	}

	// 向队列追加新拓展块
	void LLMClient::pushExtend(const std::string& extend) {
		std::lock_guard<std::mutex> lock(mtxqExtend_);
		qExtend_.push(extend);
	}

	// 清空拓展块队列
	void LLMClient::clearExtend(void) {
		std::lock_guard<std::mutex> lock(mtxqExtend_);
		qExtend_ = std::queue<std::string>{};
	}

	/*
	通讯线程相关
	*/

	// 等待线程结束并在结束后销毁线程
	void LLMClient::joinThread(void) {
		if (threadRequest) {
			if (threadRequest->joinable()) threadRequest->join();
			threadRequest.reset();
		}
	}

	/*
	Post 回调 Functor
	*/

	LLMClient::Receiver::Receiver(LLMClient& client, StreamContext& context) : llmClient_(client), ctxStream_(context) {
		ctxStream_.bufRsp_.clear();
		ctxStream_.beg_ = 0;
	}

	// 回调函数本体
	bool LLMClient::Receiver::operator()(const char* data, size_t len) {
		if (llmClient_.shouldStop()) return false;

		ctxStream_.bufRsp_.append(data, len);

		if (ctxStream_.bufRsp_.size() + len > 8192) {
			ctxStream_.bufRsp_.erase(0, ctxStream_.beg_);
			ctxStream_.beg_ = 0;
		}

		size_t pos = ctxStream_.beg_;
		while ((pos = ctxStream_.bufRsp_.find('\n', ctxStream_.beg_)) != std::string::npos) {
			std::string line = ctxStream_.bufRsp_.substr(ctxStream_.beg_, pos - ctxStream_.beg_);
			ctxStream_.beg_ = pos + 1;

			if (!line.empty() && (line.back() == '\r')) line.pop_back();

			if (line.empty() || line[0] == ':') continue;

			//  非 data 对象默认当作错误体处理 （*也许有风险，不确定是否在所有模型供应商中，非 data chunk 必为错误体）
			if (line.compare(0, ctxStream_.prefix.size(), ctxStream_.prefix) != 0) {
				llmClient_.pushExtend(line);
			}

			std::string dataContent = line.substr(ctxStream_.prefix.size());

			if (dataContent == "[DONE]") return true;

			llmClient_.pushChunk(dataContent);
		}

		return true;
	}

	void LLMClient::Receiver::flush(void) {
		if (ctxStream_.beg_ >= ctxStream_.bufRsp_.size()) return;

		std::string line = ctxStream_.bufRsp_.substr(ctxStream_.beg_);

		if (!line.empty() && line.back() == '\r') line.pop_back();

		if (line.empty() || line[0] == ':') return;

		if (line.compare(0, ctxStream_.prefix.size(), ctxStream_.prefix) != 0)
			llmClient_.pushExtend(line);
		else
			llmClient_.pushChunk(line.substr(ctxStream_.prefix.size()));
	}
}
